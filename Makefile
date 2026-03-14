NAME	= philo

CC		= cc
CFLAGS	= -Wall -Wextra -Werror -pthread -g

SRCS	= main.c \
		  init_data.c \
		  launch.c \
		  philo_routine.c \
		  mananger_routine.c \
		  free_data.c \
		  utils.c \
		  validation.c \
		  eat.c

OBJS	= $(SRCS:.c=.o)

all:	$(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
