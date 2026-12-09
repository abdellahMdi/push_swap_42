#include "push_swap.h"

t_stacks	*fill_list(t_stacks *head, long	*avint, int ac)
{
	int	i;

	head = malloc(sizeof(t_stacks));
	if (!head)
		return (NULL);
	i = -1;
	while (++i < ac - 1)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	return (head);
}

void	print_list(t_stacks *head)
{
	while (head->a)
	{
		printf("%ld\n", head->a->num);
	head->a = head->a->next;
	}
}

int	main(int ac, char **av)
{
	double	disorder;
	long	*avint;
	t_stacks	*head;

	head = NULL;
	if (!check_input(ac, av))
		exit(1);
	avint = convert_to_int(ac, av);
	if (!check_is_int(ac, avint) || !check_is_dup(ac, avint))
	{
		free(avint);
		exit(1);
	}
	disorder = get_disorder(ac, avint);
	head = fill_list(head, avint, ac);
	print_list(head);
	//printf("%.2f\n", disorder);
	/*if (disorder < 0.2)
		simple();
	else if (disorder < 0.5)
		medium();
	else
		complexe();
		*/
	free(avint);
	exit(1);
}
