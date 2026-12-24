NAME = push_swap

NAME_CHECKER = checker

LIBFTPRINTF = ft_printf/libftprintf.a

LIB = libpush.a

INC = -Iincludes

GNL_INC = includes/get_next_line.h

PS_INC = includes/push_swap.h

LIB_BONUS = libpush_bonus.a

BONUS_SRC = src/checker/main_checker.c \
	    src/checker/checker_bonus.c \
	    src/checker/check_ops.c \
	    get_next_line/get_next_line.c \
	    get_next_line/get_next_line_utils.c

COMPILE_FLAGS = cc -Wall -Wextra -Werror

SRC = src/utils/check_input.c \
      src/utils/get_disorder.c \
      src/instructions/push_stack.c \
      src/instructions/reverse_rotate_stack.c \
      src/instructions/rotate_stack.c \
      src/instructions/swap_stack.c \
      src/sorting_algo/simple_algo/simple.c \
      src/sorting_algo/medium_algo/medium.c \
      src/sorting_algo/complex_algo/complex.c \
      src/push_swap/push_swap.c \
      src/sorting_algo/sort_2.c \
      src/sorting_algo/sort_3.c \
      src/sorting_algo/medium_algo/chunks_sort.c \
      src/sorting_algo/medium_algo/chunks_utlis.c \
      src/utils/parsing.c \
      src/benchmark/ft_bench.c \
      src/sorting_algo/adaptive_algo/adaptive.c \

OBJ = $(SRC:.c=.o)

BONUS_OBJS = $(BONUS_SRC:.c=.o)

all : $(NAME)

$(LIB) : $(OBJ)
	$(MAKE) -C ft_printf
	cp $(LIBFTPRINTF) $(LIB)
	ar rcs $(LIB)  $(OBJ)

$(NAME) : $(LIB) main.c
	$(COMPILE_FLAGS) main.c $(LIB) $(INC) -o $(NAME)

%.o:%.c $(PS_INC) $(GNL_INC)
	$(COMPILE_FLAGS) -c $(INC) $< -o $@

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

$(NAME_CHECKER) : $(LIB_BONUS) $(LIB)
	$(COMPILE_FLAGS) $(LIB_BONUS) $(LIB) $(INC) -o $(NAME_CHECKER)

.PHONY : all bonus re clean fclean

