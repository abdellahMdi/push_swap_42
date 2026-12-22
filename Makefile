NAME = push_swap

LIBFTPRINTF = ft_printf/libftprintf.a

LIB = libpush.a

INC = -Iincludes


SRC = src/check_input.c \
      src/get_disorder.c \
      src/push_stack.c \
      src/reverse_rotate_stack.c \
      src/rotate_stack.c \
      src/swap_stack.c \
      src/simple.c \
      src/medium.c \
      src/complex.c \
      src/push_swap.c \
      src/sort_2.c \
      src/sort_3.c \
      src/chunks_sort.c \
      src/chunks_utlis.c \
      src/parsing.c \
      src/optimisation/ft_bench.c \
      src/optimisation/optimisation.c \
      src/adaptive.c 
OBJ = $(SRC:.c=.o)

all : $(NAME)

$(LIB) : $(OBJ)
	$(MAKE) -C ft_printf
	cp $(LIBFTPRINTF) $(LIB)
	ar rcs $(LIB)  $(OBJ)

$(NAME) : $(LIB) main.c ft_printf
	cc -g -Wall -Wextra -Werror  main.c $(LIB) $(INC) -o $(NAME)

%.o:%.c ./includes/push_swap.h
	cc -g -Wall -Wextra -Werror $(INC) -c $< -o $@

clean :
	$(MAKE) -C ft_printf clean
	rm -f $(OBJ)

fclean : clean
	$(MAKE) -C ft_printf fclean
	rm -f $(NAME) $(LIB)

re : fclean all

bonus :
	touch gss

.PHONY : all re clean fclean
