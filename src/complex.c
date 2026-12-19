/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   complex.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:07:10 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/19 12:53:10 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"


void    quick_sort_b(t_stacks **head, t_chunks chunk);
 
size_t  partition_a(t_stacks **head, size_t first, size_t last)
{
    size_t  pivot;
    size_t  count;
    int 	rot;
 
	pivot = (first + last) / 2;
	count = last - first + 1;
	rot = 0;
    while (count--)
    {
        if ((*head)->a->index <= pivot)
            pb(head);
        else
        {
            ra(head);
            rot++;
        }
    }
    if (rot != ft_lstsize((*head)->a))
        while (rot--)
            rra(head);
    return (pivot);
}
 
size_t  partition_b(t_stacks **head, size_t first, size_t last)
{
    size_t  pivot;
    size_t  count;
    int		rot;
 
	pivot = (last + first) / 2;
	count = last - first + 1;
	rot = 0;
    while (count--)
    {
        if ((*head)->b->index > pivot)
            pa(head);
        else
        {
            rb(head);
            rot++;
        }
    }
    if (rot != ft_lstsize((*head)->b))
        while (rot--)
            rrb(head);
    return (pivot);
}
 
void    quick_sort_a(t_stacks **head, t_chunks chunk)
{
    size_t  mid;
	t_stack	*tmp;

    if (chunk.max <= chunk.min)
        return ;
    if (chunk.max - chunk.min == 1)
    {
		tmp = (*head)->a->next;
        if ((*head)->a->index > tmp->index)
            sa(head);
        return ;
    }
    mid = partition_a(head, chunk.min, chunk.max);
    quick_sort_a(head, (t_chunks){mid + 1, chunk.max});
    quick_sort_b(head, (t_chunks){chunk.min, mid});
}
 
void    quick_sort_b(t_stacks **head, t_chunks chunk)
{
    size_t  mid;
	t_stack	*tmp;
	
    if (chunk.max == chunk.min)
	{
        pa(head);
		return ;
	}
    if (chunk.max - chunk.min == 1)
    {
		tmp = (*head)->b->next;
        if ((*head)->b->index < tmp->index)
            sb(head);
        pa(head);
        pa(head);
        return ;
    }
    mid = partition_b(head, chunk.min, chunk.max);
    quick_sort_a(head, (t_chunks){mid + 1, chunk.max});
    quick_sort_b(head, (t_chunks){chunk.min, mid});
}
 
char    *complexe(t_stacks **head)
{
    set_index(head);
    quick_sort_a(head, (t_chunks){0, ft_lstsize((*head)->a) - 1});
    return ("complex");
}