NAME = push_swap

LIB = libpush.a

INC = -Iincludes

SRC = src/check_input.c \
      src/get_disorder.c \

OBJ = $(SRC:.c=.o)

all : $(NAME)

$(LIB) : $(OBJ)
	ar rcs $(LIB)  $(OBJ)

$(NAME) : $(LIB)
	cc -g -Wall -Wextra -Werror main.c $(LIB) $(INC) -o $(NAME)

%.o:%.c includes/push_swap.h
	cc -g -Wall -Wextra -Werror $(INC) -c $< -o $@

clean : 
	rm -f $(OBJ)

fclean : clean
	rm -f $(NAME) $(LIB)

re : fclean all

.PHONY : all re clean fclean
