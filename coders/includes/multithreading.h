/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   multithreading.h                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:33:47 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:33:47 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MULTITHREADING_H
# define MULTITHREADING_H
# include <pthread.h>
# include <sys/time.h>
# include <time.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdio.h>
# include <string.h>

/*
** ─── ENUMS ───
*/

typedef enum e_scheduler
{
	CODEX_SCHED_FIFO,
	CODEX_SCHED_EDF
}	t_scheduler;

/*
** ─── FORWARD DECLARATIONS ───
*/

typedef struct s_data	t_data;
typedef struct s_coder	t_coder;

/*
** ─── cleanup.c ───
*/
void	cleanup_partial_dongles(t_data *data, int count);
int		cleanup_partial_coders(t_data *data, int count);
void	broadcast_all_dongles(t_data *data);
void	join_started_threads(t_data *data, int count);
void	cleanup_data(t_data *data);

/*
** ─── HEAP (pour scheduler EDF et FIFO) ───
** Le heap sert de file de priorité pour chaque dongle.
** FIFO  → priority = request_time (premier arrivé)
** EDF   → priority = deadline (plus proche du burnout)
*/

typedef struct s_heap_node
{
	int		coder_id;
	long	priority;
}	t_heap_node;

typedef struct s_heap
{
	t_heap_node	*nodes;
	int			size;
	int			capacity;
}	t_heap;

/*
** ─── DONGLE ───
** Un dongle USB partagé entre deux coders adjacents.
** Protégé par un mutex + cond var pour la file d'attente.
*/

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	int				is_used;
	long			available_at;
	t_heap			queue;
}	t_dongle;

/*
** ─── CODER ───
** Chaque coder = un thread qui boucle : compile → debug → refactor.
*/

struct s_coder
{
	int				id;
	pthread_t		thread;
	int				compiles_done;
	long			last_compile_time;
	t_dongle		*left_dongle;
	t_dongle		*right_dongle;
	t_data			*data;
	pthread_mutex_t	lock;
};

/*
** ─── DATA (état global de la simulation) ───
*/

struct s_data
{
	int				nb_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				nb_compiles_req;
	long			dongle_cooldown;
	t_scheduler		scheduler;
	long			start_time;
	int				sim_running;
	pthread_mutex_t	sim_lock;
	pthread_mutex_t	write_lock;
	t_coder			*coders;
	t_dongle		*dongles;
};

/*
** ─── parse.c ───
*/
int		parse_args(int argc, char **argv, t_data *data);

/*
** ─── init.c ───
*/
int		init_data(t_data *data);

/*
** ─── cleanup.c ───
*/
void	cleanup_partial_dongles(t_data *data, int count);
int		cleanup_partial_coders(t_data *data, int count);

/*
** ─── time_utils.c ───
*/
long	get_time_ms(void);
long	elapsed_ms(t_data *data);
void	ft_usleep(long ms, t_data *data);

/*
** ─── sim_utils.c ───
*/
int		is_sim_running(t_data *data);
void	stop_simulation(t_data *data);

/*
** ─── print.c ───
*/
void	print_action(t_data *data, int coder_id, char *msg);

/*
** ─── heap.c ───
*/
int		heap_init(t_heap *heap, int capacity);
void	heap_push(t_heap *heap, int coder_id, long priority);
int		heap_peek_id(t_heap *heap);
void	heap_pop(t_heap *heap);

/*
** ─── dongle.c ───
*/
void	take_dongles(t_coder *coder);
void	release_dongles(t_coder *coder);

/*
** ─── dongle_utils.c ───
*/
void	request_dongle(t_coder *coder, t_dongle *dongle);
void	free_dongle(t_dongle *dongle, long cooldown);

/*
** ─── routine.c ───
*/
void	*coder_routine(void *arg);

/*
** ─── monitor.c ───
*/
void	*monitor_routine(void *arg);

#endif
