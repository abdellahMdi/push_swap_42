NAME = push_swap

LIB = libpush.a

INC = -Iincludes

SRC = src/check_input.c \
      src/get_disorder.c 

all : $(NAME)

$(NAME) : 
	cc -Wall -Wextra -Werror -g main.c 

clean : 
	rm -f 

fclean : clean
	rm -f

re : fclean all

.PHONY : all re clean fclean
