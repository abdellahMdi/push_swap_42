/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:00:01 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/22 09:11:00 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

int	is_sorted(t_stacks *head)
{
	t_stack	*tmp;
	t_stack	*next;

	tmp = head->a;
	while (tmp && tmp->next)
	{
		next = tmp->next;
		if (next->num < tmp->num)
			return (0);
		tmp = next;
	}
	return (1);
}

static int	get_min_pos(t_stack *tmp)
{
	t_stack	*min;
	int		pos;
	int		min_pos;

	min = tmp;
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
	return (min_pos);
}

void	selection_sort(t_stacks **head)
{
	int	min_pos;
	int	size;

	size = ft_lstsize((*head)->a);
	while (size > 1)
	{
		min_pos = get_min_pos((*head)->a);
		if (min_pos <= size / 2)
		{
			while (min_pos--)
				ra(head);
		}
		else
		{
			while (min_pos++ < size)
				rra(head);
		}
		pb(head);
		size--;
	}
	size = ft_lstsize((*head)->b);
	while (size--)
		pa(head);
}

char	*simple(t_stacks **head)
{
	selection_sort(head);
	return ("Simple");
}
