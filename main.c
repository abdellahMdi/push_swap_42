#include "push_swap.h"

t_stacks	*allocate_and_fill_list(t_stacks *head, long	*avint, int ac)
{
	int	i;

	head = malloc(sizeof(t_stacks));
	if (!head)
		return (NULL);
	head->operations = malloc(50000);
	ft_memset(head->operations, '$', 50000);
	i = -1;
	while (++i < ac - 1)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	return (head);
}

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


void	insertion_sort(t_stacks **head)
{
	t_stack *head2;
	int	size;
	t_stack *tmp;
	int	pos;
	t_stack *tmp2;


	tmp2 = (*head)->a;
	head2 = NULL;
	size = ft_lstsize((*head)->a);
	pos = 0;
	while (tmp2)
	{
		tmp = tmp2->next;
		while (tmp)
		{
			if (tmp->num < tmp2->num)
			{
					while (pos--)
					{
						pb(head);
						ft_printf("pb\n");
					}
			sa(head);
			ft_printf("sa\n");
			}
			tmp = tmp->next;
		}
		pos++;
		tmp2 = tmp2->next;
	}
	size = ft_lstsize((*head)->b);
	while (size--)
	{
		pa(head);
		ft_printf("pa\n");
	}
}

void	selection_sort(t_stacks **head)
{
	t_stack	*min;
	t_stack	*head2;
	t_stack	*tmp;
	int		pos;
	int		min_pos;
	int		t;
	int		size;

	head2 = NULL;
	size = ft_lstsize((*head)->a);
	while (size > 1)
	{
		head2 = (*head)->a;
		min = (head2);
		tmp	= (head2);
		pos = 0;
		min_pos = 0;
		while (tmp)
		{
			if (tmp->num < min->num)
			{
				min = tmp;
				min_pos = pos;
			}
			pos++;
			tmp = tmp->next;
		}
		if (min_pos <= pos / 2)
		{
			while (min_pos--)
			{
				ra(head);
				ft_printf("ra\n");
			}
		}
		else
		{
			t = pos - min_pos;
			while (t--)
			{
				rra(head);
				ft_printf("rra\n");
			}
		}
		pb(head);
		ft_printf("pb\n");
		size--;
	}
	size = ft_lstsize((*head)->b);
	while (size--)
	{
		pa(head);
		ft_printf("pa\n");
	}
}

void	simple(t_stacks **head)
{
	insertion_sort(head);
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
	head = allocate_and_fill_list(head, avint, ac);
	// print_list_a(head);
	// printf("---------------------------\n");
	// printf("%.2f\n", disorder);
	// if (disorder < 0.2)
		simple(&head);
	// print_list_a(head);
	/*
	else if (disorder < 0.5)
		medium();
	else
		complexe();
		*/
	free(avint);
	exit(1);
}
