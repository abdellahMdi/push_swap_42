#include "push_swap.h"
#include "get_next_line/get_next_line.h"
#include "push_swap.h"

void	free_split(char **avclean)
{
	int	i;

	i = 0;
	while (avclean[i])
		free(avclean[i++]);
	free(avclean);
}

void	error_exit(char **avclean, long *avint)
{
	if (avclean)
		free_split(avclean);
	free(avint);
	write(2, "Error\n", 6);
	exit(1);
}

static t_stacks	*allocate_and_fill_list(long *avint, int n)
{
	int			i;
	t_stacks	*head;

	head = ft_calloc(1, sizeof(t_stacks));
	if (!head)
		error_exit(NULL, avint);
	i = -1;
	while (++i < n)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	free(avint);
	return (head);
}

void	check_invalid_args(int ac, char **av)
{
	int	i;
	int	counter;

	i = 1;
	while (i < ac)
	{
		counter = 0;
		while ((av[i][counter] <= 13 && av[i][counter] >= 7)
			|| av[i][counter] == ' ' || !av[i][counter])
		{
			if (!av[i][counter])
				error_exit(NULL, NULL);
			counter++;
		}
		i++;
	}
}

void choose_operation(char c1, char c2, char c3, t_stacks *head)
{
	if (c1 == 's' && c2 == 'a' && c3 == '0')
		sa(&head);
	else if (c1 == 's' && c2 == 'b' && c3 == '0')
		sb(&head);
	else if (c1 == 's' && c2 == 's' && c3 == '0')
		ss(&head);
	else if (c1 == 'r' && c2 == 'a' && c3 == '0')
		ra(&head);
	else if (c1 == 'r' && c2 == 'b' && c3 == '0')
		rb(&head);
	else if (c1 == 'r' && c2 == 'r' && c3 == '0')
		rr(&head);
	else if (c1 == 'p' && c2 == 'a' && c3 == '0')
		pa(&head);
	else if (c1 == 'p' && c2 == 'b' && c3 == '0')
		pb(&head);
	else if (c1 == 'r' && c2 == 'r' && c3 == 'a')
		rra(&head);
	else if (c1 == 'r' && c2 == 'r' && c3 == 'b')
		rrb(&head);
	else if (c1 == 'r' && c2 == 'r' && c3 == 'r')
		rrr(&head);
}

void sorte_using_ops(t_stacks *head, t_operations *operations)
{
	while (operations)
	{
		choose_operation(operations->c1, operations->c2, operations->c3, head);
		operations = operations->next;
	}
}

char	*verify_if_sorted(t_stacks *head)
{
	t_stack	*tmp;
	t_stack	*next;

	if (head->b)
		return ("KO");
	tmp = head->a;
	while (tmp && tmp->next)
	{
		next = tmp->next;
		if (next->num < tmp->num)
			return ("KO");
		tmp = next;
	}
	return ("OK");
}

static void	init_operations(t_stacks *head, t_operations *ops)
{
	size_t	size;

	size = 0;
	while (ops)
	{
		size++;
		ops = ops->next;
	}
	head->operations = malloc(size + 1);
	if (!head->operations)
		exit(1);
	ft_memset(head->operations, '$', size);
	head->operations[size] = '\0';
}

static void	free_ops(t_operations *ops)
{
	t_operations	*next;

	while (ops)
	{
		next = ops->next;
		free(ops);
		ops = next;
	}
}

void	checker_push_swap(int ac, char **av)
{
	long		*avint;
	t_stacks	*head;
	t_operations *ops;
	char		**avclean;
	int			i;

	if (ac < 2)
		return ;
	i = 0;
	avint = convert_args(ac, av);
	avclean = string_handler(ac, av);
	while (avclean && avclean[i])
		i++;
	head = allocate_and_fill_list(avint, i);
	ops = read_op();
	init_operations(head, ops);
	if (head && avclean)
	{
		sorte_using_ops(head, ops);
		ft_printf("%s", verify_if_sorted(head));
	}
	free_ops(ops);
	if (avclean)
		free_split(avclean);
	ft_lstclear(&head->a);
	ft_lstclear(&head->b);
	free(head->operations);
	free(head);
}

