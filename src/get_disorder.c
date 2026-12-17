/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_disorder.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 08:09:17 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/17 21:43:05 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_disorder(int ac, long *av)
{
	int		i;
	int		j;
	size_t	mistakes;
	int	res;

	i = 0;
	mistakes = 0;
	while (i < ac)
	{
		j = i + 1;
		while (j < ac - 1)
		{
			if (av[i] > av[j])
				mistakes++;
			j++;
		}
		i++;
	}
	ac--;
	res = (mistakes / ((ac * (ac - 1)) / 2)) * 10000;
	return (res);
}

long	*convert_to_int(int ac, char **av)
{
	int	i;
	long	*avint;

	avint = malloc(sizeof(long) * ac);
	if (!avint)
		return (NULL);
	i = 0;
	while (i < ac)
	{
		avint[i] = ft_atoi(av[i]);
		i++;
	}
	return (avint);
}
