#include "push_swap.h"

void	print_list_a(t_stacks *tmp)
{
	t_stack	*a;

	a = tmp->a;
	while (a)
	{
		printf("%ld\n", a->num);
		a = a->next;
	}
}

int	main(int ac, char **av)
{
	
	push_swap(ac, av);
}
