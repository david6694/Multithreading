NAME = Multithreading

SRC =	srcs/main.c \
		srcs/parse.c \
		srcs/init.c \
		srcs/cleanup.c \
		srcs/time_utils.c \
		srcs/sim_utils.c \
		srcs/print.c \
		srcs/heap.c \
		srcs/dongle.c \
		srcs/dongle_utils.c \
		srcs/routine.c \
		srcs/monitor.c


RM = rm -f

CC = cc

CFLAGS = -Wall -Wextra -Werror

LDFLAGS = -pthread

OFILES = $(SRC:.c=.o)

.c.o:
	$(CC) $(CFLAGS) -c $< -o $@

$(NAME): $(OFILES)
	$(CC) $(CFLAGS) $(OFILES) $(LDFLAGS) -o $(NAME)

all: $(NAME)

clean:
	$(RM) $(OFILES)

fclean: clean
	$(RM) $(NAME)

re: fclean all

.PHONY: all clean fclean re
