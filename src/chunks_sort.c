/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks_sort.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 13:39:54 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/14 13:43:36 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static void	push_chunks_to_b(t_stacks **head, t_chunks **chunks)
{
	t_stack	*a;
	size_t	i;
	size_t	count;

	i = 0;
	while (chunks[i])
	{
		count = chunks[i]->max - chunks[i]->min + 1;
		while (count)
		{
			a = (*head)->a;
			if (a->index >= chunks[i]->min && a->index <= chunks[i]->max)
			{
				pb(head);
				ft_printf("pb\n");
				count--;
			}
			else
			{
				ra(head);
				ft_printf("ra\n");
			}
		}
		i++;
	}
}

static size_t	find_max_pos(t_stack *b)
{
	size_t	max;
	size_t	i;
	size_t	pos;

	max = b->index;
	i = 0;
	pos = 0;
	while (b)
	{
		if (b->index > max)
		{
			max = b->index;
			pos = i;
		}
		b = b->next;
		i++;
	}
	return (pos);
}

static void	rotate_b(t_stacks **head, size_t pos)
{
	size_t	cost_rb;
	size_t	cost_rrb;

	cost_rb = pos;
	cost_rrb = ft_lstsize((*head)->b) - pos;
	if (cost_rb <= cost_rrb)
	{
		while (cost_rb--)
		{
			rb(head);
			ft_printf("rb\n");
		}
	}
	else
	{
		while (cost_rrb--)
		{
			rrb(head);
			ft_printf("rrb\n");
		}
	}
}

static void	push_back_to_a(t_stacks **head)
{
	t_stack	*b;

	b = (*head)->b;
	while (b)
	{
		rotate_b(head, find_max_pos(b));
		pa(head);
		ft_printf("pa\n");
		b = (*head)->b;
	}
}

void	chunks_sort(t_stacks **head)
{
	t_chunks	**chunks;
	size_t		n;
	size_t		number_of_chunks;
	size_t		i;

	if (!(*head)->a)
		exit(1);
	n = ft_lstsize((*head)->a);
	number_of_chunks = ft_sqrt(n);
	chunks = chunks_create(n, number_of_chunks);
	set_index(head);
	push_chunks_to_b(head, chunks);
	push_back_to_a(head);
	i = 0;
	while (chunks[i])
		free(chunks[i++]);
	free(chunks);
}
