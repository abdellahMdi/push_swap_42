NAME = push_swap

LIBFTPRINTF = ft_printf/libftprintf.a

LIB = libpush.a

INC = -Iincludes


SRC = src/check_input.c \
      src/get_disorder.c \
	  src/allowed_ops.c

OBJ = $(SRC:.c=.o)

all : $(NAME)

$(LIB) : $(OBJ)
	$(MAKE) -C ft_printf
	cp $(LIBFTPRINTF) $(LIB)
	ar rcs $(LIB)  $(OBJ)

$(NAME) : $(LIB) main.c
	cc -g -Wall -Wextra -Werror  main.c $(LIB) $(INC) -o $(NAME)

%.o:%.c includes/push_swap.h
	cc -g -Wall -Wextra -Werror $(INC) -c $< -o $@

clean :
	$(MAKE) -C ft_printf clean
	rm -f $(OBJ)

fclean : clean
	$(MAKE) -C ft_printf fclean
	rm -f $(NAME) $(LIB)

re : fclean all

.PHONY : all re clean fclean
