/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 06:38:56 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/22 09:24:38 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stacks	*allocate_and_fill_list(long *avint, int n)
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

void	do_do(t_stacks **head, t_stack *node1, t_stack *node3)
{
	if (node3->num > node1->num)
	{
		rra(head);
		sa(head);
	}
	else
		rra(head);
}

void	sort_3(t_stacks **head)
{
	t_stack	*node2;
	t_stack	*node3;
	t_stack	*node1;

	node1 = (*head)->a;
	node2 = (*head)->a->next;
	node3 = node2->next;
	if (node1->num > node2->num)
	{
		if (node2->num > node3->num)
		{
			ra(head);
			sa(head);
		}
		else if (node3->num > node1->num)
			sa(head);
		else
			ra(head);
	}
	else if (node2->num > node3->num)
		do_do(head, node1, node3);
}

void	print_operations(char *str)
{
	int	i;

	i = 0;
	while (str[i] && str[i] != '$')
	{
		check_char(str[i]);
		i++;
	}
}
