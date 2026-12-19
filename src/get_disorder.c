/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_disorder.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 08:09:17 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/19 17:51:44 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_disorder(int ac, long *av)
{
	int		i;
	int		j;
	size_t	mistakes;
	int		res;

	i = 0;
	mistakes = 0;
	while (i < ac)
	{
		j = i + 1;
		while (j < ac - 1)
		{
			if (av[i] > av[j])
				mistakes += 10000;
			j++;
		}
		i++;
	}
	res = (mistakes / (ac * (ac - 1) / 2));
	return (res);
}

long	*convert_to_int(int ac, char **av)
{
	int		i;
	long	*avint;

	avint = malloc(sizeof(long) * ac);
	if (!avint)
		return (NULL);
	i = 0;
	while (i < ac)
	{
		if (!ft_atoi_safe(av[i], &avint[i]))
			error_exit(av, avint);
		i++;
	}
	return (avint);
}
