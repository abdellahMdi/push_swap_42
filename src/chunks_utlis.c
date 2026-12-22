/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   chunks_utlis.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/14 13:37:47 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/22 09:24:25 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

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

static void	fill_chunks(t_chunks **chunks, size_t n, size_t number_of_chunks)
{
	size_t	i;
	size_t	chunk_size;

	chunk_size = n / number_of_chunks;
	i = 0;
	while (i < number_of_chunks)
	{
		chunks[i] = malloc(sizeof(t_chunks));
		if (!chunks[i])
		{
			while (i)
				free(chunks[--i]);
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
}

t_chunks	**chunks_create(size_t n, size_t number_of_chunks)
{
	t_chunks	**chunks;

	chunks = malloc(sizeof(t_chunks *) * (number_of_chunks + 1));
	if (!chunks)
	{
		write(2, "Error\n", 6);
		exit(1);
	}
	fill_chunks(chunks, n, number_of_chunks);
	return (chunks);
}

void	set_index(t_stacks **head)
{
	t_stack		*a;
	t_stack		*tmp;

	a = (*head)->a;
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
}
