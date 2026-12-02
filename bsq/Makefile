# **************************************************************************** #
#                                                                              #
#                                                         :::      ::::::::    #
#    Makefile                                           :+:      :+:    :+:    #
#                                                     +:+ +:+         +:+      #
#    By: login <login@student.42.fr>                +#+  +:+       +#+         #
#                                                 +#+#+#+#+#+   +#+            #
#    Created: 2026/12/02 10:00:00 by login             #+#    #+#              #
#    Updated: 2026/12/02 10:00:00 by login            ###   ########.fr        #
#                                                                              #
# **************************************************************************** #

NAME	= bsq

CC		= cc
CFLAGS	= -Wall -Wextra -Werror
INC		= -I includes

SRCS	= srcs/main.c \
		  srcs/read_file.c \
		  srcs/parse_header.c \
		  srcs/parse_map.c \
		  srcs/solve.c \
		  srcs/print.c \
		  srcs/utils.c

OBJS	= $(SRCS:.c=.o)

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) -o $(NAME)

%.o: %.c includes/bsq.h
	$(CC) $(CFLAGS) $(INC) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
