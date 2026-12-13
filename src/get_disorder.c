/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_disorder.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 08:09:17 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/13 08:09:23 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

float	get_disorder(int ac, long *av)
{
	int		i;
	int		j;
	size_t	mistakes;
	float	res;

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
	res = (double)mistakes / ((ac * (ac - 1)) / 2);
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
	while (i < ac - 1)
	{
		avint[i] = ft_atoi(av[i + 1]);
		i++;
	}
	return (avint);
}
