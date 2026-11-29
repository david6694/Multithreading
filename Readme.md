# Multithreading

## Description

Multithreading is a concurrent simulation in which multiple coder threads compete for shared USB dongles.
Each coder repeatedly performs the cycle: take dongles -> compile -> debug -> refactor.

The project models synchronization and scheduling constraints with two policies:

- `fifo`: first coder waiting for a dongle gets priority.
- `edf`: priority goes to the coder with the closest burnout deadline.

Purpose of the project:

- design a thread-safe shared-resource system;
- prevent deadlocks and race conditions;
- handle graceful shutdown in normal and error cases;
- compare scheduling behavior (`fifo` vs `edf`) under contention.

The source code is in the `coders/` folder.

## Instructions

### Compilation

From `coders/`:

```bash
make
```

Available Make targets:

- `make`
- `make clean`
- `make fclean`
- `make re`

### Installation

No installation step is required beyond compilation.
The binary `Multithreading` is produced in `coders/`.

### Execution

```bash
./Multithreading nb_coders t_burnout t_compile t_debug t_refactor nb_compiles cooldown scheduler
```

Parameters:

- `nb_coders`: number of coder threads.
- `t_burnout`: maximum delay (ms) without compiling before burnout.
- `t_compile`: compile duration (ms).
- `t_debug`: debug duration (ms).
- `t_refactor`: refactor duration (ms).
- `nb_compiles`: number of compilations each coder must reach (0 = unbounded).
- `cooldown`: dongle unavailability after release (ms).
- `scheduler`: `fifo` or `edf`.

### Example runs

Bounded simulation (stops when each coder reaches 3 compilations):

```bash
./Multithreading 3 800 150 120 100 3 0 fifo
```

Unbounded simulation (stops on burnout):

```bash
./Multithreading 2 600 250 250 250 0 50 edf
```

Quick manual check:

```bash
make re
./Multithreading 2 800 100 100 100 2 0 fifo
./Multithreading 2 800 100 100 100 2 0 edf
./Multithreading 1 500 300 200 200 0 0 fifo
```

Expected checks:

- build succeeds without errors;
- simulation stops at `nb_compiles` when provided;
- unbounded simulation stops on burnout.

## Blocking cases handled

The implementation addresses the following concurrency blocking risks:

- **Circular wait / deadlock on two dongles**: coders acquire dongles in a deterministic global order (by dongle id), preventing opposite lock acquisition orders.
- **Single-coder permanent wait**: special handling for `nb_coders == 1` avoids waiting forever for a second dongle that does not exist.
- **Waiters stuck during shutdown**: global stop broadcasts wake blocked threads on dongle condition variables, so waiting coders can exit.
- **Cooldown blocking**: when a dongle is released, it remains unavailable until `available_at`; waiters use condition waiting logic to sleep until usable.
- **Startup failure with partially created threads**: if thread creation fails mid-startup, already started threads are joined and simulation stop is propagated.
- **Priority inversion in waiting order**: waiting coders are ordered through a priority queue (heap) according to selected scheduler (`fifo` request time or `edf` deadline).

## Thread synchronization mechanisms

The project uses these synchronization primitives:

- **`pthread_mutex_t` per dongle**: protects dongle state (`is_used`, queue, cooldown timestamp).
- **`pthread_cond_t` per dongle**: blocks coders waiting for dongle availability and wakes them on release or shutdown broadcast.
- **`pthread_mutex_t` per coder**: protects per-coder mutable fields (for example compile count and last compile timestamp).
- **Global simulation mutex (`sim_lock`)**: protects the global running flag.
- **Global write mutex (`write_lock`)**: serializes console output to avoid interleaved logs.
- **Thread lifecycle control**: `pthread_create` to start coder and monitor threads, `pthread_join` to guarantee clean termination.
- **Timed waiting**: `pthread_cond_timedwait` is used to wait for cooldown expiration without active busy-wait loops.

## Resources

References used for design and implementation:

- POSIX threads manual pages: `pthread_create(3)`, `pthread_join(3)`, `pthread_mutex_lock(3)`, `pthread_cond_wait(3)`, `pthread_cond_timedwait(3)`.
- 42 concurrency and synchronization guidelines for multi-threaded C projects.
- General OS/concurrency concepts: deadlock prevention, fairness, and priority scheduling.

### AI usage disclosure

AI was used as an assistant tool for selected tasks:

- drafting and improving technical documentation text;
- validating logging behavior;
- helping rephrase synchronization explanations for clarity.

AI was **not** used to replace understanding of the concurrency model.
All design choices, code integration, and final validation remained under manual control.

## Output

Log format:

```text
<timestamp_ms_since_start> <coder_id> <action>
```

Example actions:

- `has taken a dongle`
- `is compiling`
- `is debugging`
- `is refactoring`
- `burned out`
