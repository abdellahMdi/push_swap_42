/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:07:10 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/14 17:20:36 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

size_t	partiton(t_stacks **head, size_t first_box, size_t last_box)
{
    size_t	pivot;
    size_t count;
	t_stack	*a;
	size_t	rot;

	rot = 0;
    pivot = (first_box + last_box) / 2;
    count = last_box - first_box + 1;
    while (count)
    {
		a = (*head)->a; 
        if (a->index <= pivot)
        {
			pb(head);
			ft_printf("pb\n");
		}
		else
		{
			ra(head);
			ft_printf("ra\n");
			rot++;
		}
		count--;
	}
	while (rot--)
	{
		rra(head);
		ft_printf("rra\n");
	}
	return (pivot);
}

void	quick_sort(t_stacks **head, t_chunks chunk)
{
    size_t  mid;
	t_chunks	left;
	t_chunks	right;
	size_t	i;
	
    if (chunk.max <= chunk.min)
		return ;
	mid = 0;
	mid = partiton(head, chunk.min, chunk.max);
	left.min = chunk.min;
	left.max = mid;
	right.min = mid + 1;
	right.max = chunk.max;
	quick_sort(head, right);
	i = left.max - left.min + 1;
	while (i--)
	{
		pa(head);
		ft_printf("pa\n");
	}
	quick_sort(head, left);
}

void    complex(t_stacks **head)
{
    t_chunks    chunk;
    
	set_index(head);
	chunk.min = 0;
	chunk.max = ft_lstsize((*head)->a) - 1;
    quick_sort(head, chunk);
}
