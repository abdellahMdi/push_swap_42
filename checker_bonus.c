#include "push_swap.h"
#include "get_next_line/get_next_line.h"
#include "push_swap.h"

void	free_split(char **avclean)
{
	int	i;

	i = -1;
	while (avclean[++i])
		free(avclean[i]);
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
	size_t		size;

	head = ft_calloc(1, sizeof(t_stacks));
	if (!head)
		error_exit(NULL, avint);
	size = (2 * n) + ((n * n) / 2);
	head->operations = malloc(size + 1);
	if (!head->operations)
		return (head);
	ft_memset(head->operations, '$', size);
	head->operations[size] = '\0';
	i = -1;
	while (++i < n)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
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

char *verify_if_sorted(t_stacks *head)
{
	long prev;
	t_stack *tmp;

	if(head->b)
		return ("KO");
	tmp = head->a;
	if (tmp)
		prev = head->a->num;
	while (head->a)
	{
		if (prev > tmp->num)
			return ("KO");
		prev = tmp->num;
		tmp = tmp->next;
	}
	return ("OK");
}

void	checker_push_swap(int ac, char **av)
{
	long		*avint;
	t_stacks	*head;
	t_operations *ops;
	char		**avclean;
	int			i;
	t_op		*operations_head;

	i = 0;
	avint = convert_args(ac, av);
	avclean = string_handler(ac, av);
	while (avclean && avclean[i])
		i++;
	head = allocate_and_fill_list(avint, i);
	ops = read_op();
	if (avint && head && avclean && ops)
	{
		sorte_using_ops(head, ops);
		ft_printf("%s", verify_if_sorted(head));
	}
	
	ft_lstclear(&head->a);
	ft_lstclear(&head->b);
	free(head->operations);
	free_split(avclean);
	free(head);
	free(avint);
}

