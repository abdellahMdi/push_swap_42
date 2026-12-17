/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   simple.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:00:01 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/17 22:34:46 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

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

char	*simple(t_stacks **head)
{
	selection_sort(head);
	return ("Simple");
}