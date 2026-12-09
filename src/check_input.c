/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_input.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 10:11:58 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/09 14:38:30 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_is_int(int ac, long *avint)
{
	int	i;

	i = 0;
	while (i < ac - 1)
	{
		if (avint[i] > 2147483647 || avint[i] < -2147483648)
		{
			write(1, "Error\n", 6);
			return (0);
		}
		i++;
	}
	return (1);
}

static int	is_integer(char *av)
{
	int	i;
	int	size;

	size = ft_strlen(av);
	i = 0;
	while (i < size)
	{
		if (i == 0 && (av[i] == '-' || av[i] == '+'))
			i++;
		if (!ft_isdigit(av[i]))
			return (0);
		i++;
	}
	return (1);
}

int	check_input(int ac, char **av)
{
	int	i;

	i = 1;
	if (ac < 2)
		return (0);
	while (i < ac)
	{
		if (!is_integer(av[i]))
		{
			ft_printf("Error\n");
			return (0);
		}
		i++;
	}
	return (1);
}

int	is_dup(int number, long *avint, int ac)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (i < ac - 1)
	{
		if (number == avint[i])
			count++;
		i++;
	}
	if (count > 1)
		return (1);
	return (0);
}

int	check_is_dup(int ac, long *avint)
{
	int	i;

	i = 0;
	while (i < ac - 1)
	{
		if (is_dup(avint[i], avint, ac))
		{
			ft_printf("Error\n");
			return (0);
		}
		i++;
	}
	return (1);
}
