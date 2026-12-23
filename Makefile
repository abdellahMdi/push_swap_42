NAME = push_swap

NAME_CHECKER = checker

LIBFTPRINTF = ft_printf/libftprintf.a

LIB = libpush.a

INC = -Iincludes

LIB_BONUS = libpush_bonus.a

BONUS_SRC = main_checker.c \
	    checker_bonus.c \
	    check_ops.c \
	    get_next_line.c \
	    get_next_line_utils.c

COMPILE_FLAGS = cc -Wall -Wextra -Werror -g

SRC = check_input.c \
      get_disorder.c \
      push_stack.c \
      reverse_rotate_stack.c \
      rotate_stack.c \
      swap_stack.c \
      simple.c \
      medium.c \
      complex.c \
      push_swap.c \
      sort_2.c \
      sort_3.c \
      chunks_sort.c \
      chunks_utlis.c \
      parsing.c \
      ft_bench.c \
      adaptive.c \

OBJ = $(SRC:.c=.o)

BONUS_OBJS = $(BONUS_SRC:.c=.o)

all : $(NAME)

$(LIB) : $(OBJ)
	$(MAKE) -C ft_printf
	cp $(LIBFTPRINTF) $(LIB)
	ar rcs $(LIB)  $(OBJ)

$(NAME) : $(LIB) main.c
	$(COMPILE_FLAGS) main.c $(LIB) $(INC) -o $(NAME)

%.o:%.c push_swap.h get_next_line.h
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

$(NAME_CHECKER) : $(LIB_BONUS) $(LIB)
	$(COMPILE_FLAGS) $(LIB_BONUS) $(LIB) $(INC) -o $(NAME_CHECKER)

.PHONY : all bonus re clean fclean

