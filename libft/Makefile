NAME	= libft.a
CC		= cc
CFLAGS	= -Wall -Wextra -Werror -O2 -fno-builtin
SRCS	= ft_str.c ft_mem.c ft_putstr_fd.c
OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	ar rcs $(NAME) $(OBJS)

%.o: %.c libft.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
