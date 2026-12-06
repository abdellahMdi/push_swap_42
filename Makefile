NAME = push_swap

INC = -Iincludes

all : $(NAME)




clean : 
	rm -f 

fclean : clean
	rm -f

re : fclean all

.PHONY : all re clean fclean
