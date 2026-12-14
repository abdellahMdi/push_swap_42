/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   medium.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:04:56 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/14 12:22:42 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

#include "push_swap.h"

int	ft_sqrt(int nb)
{
	int	i;

	i = 1;
	if (nb <= 0)
		return (0);
	while (i * i <= nb)
	{
		if (i * i == nb)
			return (i);
		i++;
	}
	return (i);
}

void    chunks_sort(t_stacks **head)
{
    t_stack *a;
    t_stack *b;
    t_stack *tmp;
    t_chunks	**chunks;
    size_t  n;
    size_t  number_of_chunks;
    size_t  chunk_size;
    size_t  i;
	size_t	cost_rb;
	size_t	cost_rrb;
	size_t	size_of_b;
	size_t	max;
	size_t	pos;
	size_t	count;
	
    a = (*head)->a;
    if (!a)
		exit(1);
	n = ft_lstsize(a);
    number_of_chunks = ft_sqrt(n);
    chunk_size = n / number_of_chunks;
	chunks = malloc(sizeof(t_chunks *) * (number_of_chunks + 1));
    if (!chunks)
    {
        write(2, "Error\n", 6);
        exit(1);
    }
	i = 0;
    while (i < number_of_chunks)
	{
		chunks[i] = malloc(sizeof(t_chunks));
        if (!chunks[i])
        {
			if (i)
            {
				while (i)
					free(chunks[--i]);
            }
            free(chunks);
            write(2, "Error\n", 6);
            exit(1);
        }
        chunks[i]->min = i * chunk_size;
        chunks[i]->max = chunks[i]->min + chunk_size - 1;
        i++;
	}
	chunks[number_of_chunks - 1]->max = n - 1;
	chunks[number_of_chunks] = NULL;
    while (a)
    {
		a->index = 0;
        tmp = (*head)->a;
        while (tmp)
        {
            if (a->num > tmp->num)
                a->index++;
            tmp = tmp->next;
        }
        a = a->next;
    }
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
	b = (*head)->b;
	while (b)
	{
		max = b->index;
		i = 0;
		pos = 0;
		size_of_b = ft_lstsize(b);
		tmp = b;
		while (tmp)
		{
			if (tmp->index > max)
			{
				max = tmp->index;
				pos = i;
			}
			tmp = tmp->next;
			i++;
		}
		cost_rb	= pos;
		cost_rrb = size_of_b - pos;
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
				ft_printf("rrb");
			}
		}
		pa(head);
		ft_printf("pa\n");
		b = (*head)->b;
	}
	i = 0;
	while (chunks[i])
        free(chunks[i++]);
    free(chunks);
}

void    medium(t_stacks **head)
{
    chunks_sort(head);
}
