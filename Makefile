##
## EPITECH PROJECT, 2024
## makefile
## File description:
## day10
##

SRC = src/mini.c \
	  src/str_to_array_setup.c \
	  src/my_strncmp.c \
	  src/my_strcat.c \
	  src/my_strlen.c \
	  src/my_strcmp.c \
	  src/exec_in_shell.c \
	  src/my_strcpy.c \
	  src/handle_cd.c \
	  src/env_function.c \
	  src/env_to_list.c \
	  src/list_to_array.c \
	  src/my_strdup.c \
	  src/my_strncpy.c \

OBJ = $(SRC:.c=.o)

NAME = mysh

all:    $(NAME)

CFLAGS = -Wall -W -Wextra -lcrypt -g

$(NAME): $(OBJ)
	gcc -o $(NAME) $(OBJ) $(CFLAGS)

clean:
	rm -f src/*.o

fclean: clean
	rm -f $(NAME)

re:	fclean all
