NAME = push_swap

NAME_CHECKER = checker

LIBFTPRINTF = ft_printf/libftprintf.a

LIB = libpush.a

INC = -Iincludes

LIB_BONUS = libpush_bonus.a

BONUS_SRC = main_checker.c \
	    checker_bonus.c \
	    check_ops.c \
	    get_next_line/get_next_line.c \
	    get_next_line/get_next_line_utils.c

COMPILE_FLAGS = cc -Wall -Wextra -Werror -g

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

BONUS_OBJS = $(BONUS_SRC:.c=.o)

all : $(NAME)

$(LIB) : $(OBJ)
	$(MAKE) -C ft_printf
	cp $(LIBFTPRINTF) $(LIB)
	ar rcs $(LIB)  $(OBJ)

$(NAME) : $(LIB) main.c ft_printf
	$(COMPILE_FLAGS) main.c $(LIB) $(INC) -o $(NAME)

%.o:%.c ./includes/push_swap.h ./get_next_line/get_next_line.h ./ft_printf/
	$(COMPILE_FLAGS) $(INC) -c $< -o $@

clean :
	$(MAKE) -C ft_printf clean
	rm -f $(OBJ) $(BONUS_OBJS)

fclean : clean
	$(MAKE) -C ft_printf fclean
	rm -f $(NAME) $(LIB) $(LIB_BONUS) $(NAME_CHECKER)

re : fclean all 

bonus : $(NAME_CHECKER)

$(LIB_BONUS) : $(BONUS_OBJS)
	ar rcs $(LIB_BONUS) $(BONUS_OBJS)

$(NAME_CHECKER) : $(LIB_BONUS) $(LIB) ft_printf
	$(COMPILE_FLAGS) $(LIB_BONUS) $(LIB) $(INC) -o $(NAME_CHECKER)

.PHONY : all bonus re clean fclean

