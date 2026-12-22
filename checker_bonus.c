/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checker_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 07:38:03 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/22 09:49:56 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	choose_operation(char c1, char c2, char c3, t_stacks *head)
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

void	sorte_using_ops(t_stacks *head, t_operations *operations)
{
	while (operations)
	{
		choose_operation(operations->c1, operations->c2, operations->c3, head);
		operations = operations->next;
	}
}

static void	free_all(t_stacks *head, long *avint, char **avclean,
		t_operations *ops)
{
	free_ops(ops);
	free_split(avclean);
	free(avint);
	if (!head)
		return ;
	ft_lstclear(&head->a);
	ft_lstclear(&head->b);
	free(head->operations);
	free(head);
}

void	checker_push_swap(int ac, char **av)
{
	long			*avint;
	t_stacks		*head;
	t_operations	*ops;
	char			**avclean;
	int				i;

	if (ac < 2)
		return ;
	i = 0;
	avint = convert_args(ac, av);
	avclean = string_handler(ac, av);
	while (avclean && avclean[i])
		i++;
	head = allocate_and_fill_list(avint, i);
	if (!read_op(&ops))
	{
		free_all(head, avint, avclean, ops);
		error_exit(NULL, NULL);
	}
	if (head && avclean)
	{
		sorte_using_ops(head, ops);
		ft_printf("%s", verify_if_sorted(head));
	}
	free_all(head, avint, avclean, ops);
}
