/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:43:34 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/22 09:25:16 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	ft_atoi_safe(const char *s, long *out)
{
	long	res;
	int		sign;

	res = 0;
	sign = 1;
	if (*s == '+' || *s == '-')
		if (*s++ == '-')
			sign = -1;
	if (!*s)
		return (0);
	while (*s >= '0' && *s <= '9')
	{
		res = res * 10 + (*s++ - '0');
		if (sign * res > INT_MAX || sign * res < INT_MIN)
			return (0);
	}
	if (*s)
		return (0);
	*out = (int)(sign * res);
	return (1);
}

long	*convert_args(int ac, char **av)
{
	int		i;
	char	**avclean;
	long	*avint;

	i = 0;
	if (ac < 2)
		exit(0);
	check_invalid_args(ac, av);
	avclean = string_handler(ac, av);
	if (!avclean)
		error_exit(NULL, NULL);
	while (avclean[i])
		i++;
	if (i == 0 || !check_input(i, avclean))
		error_exit(avclean, NULL);
	avint = convert_to_int(i, avclean);
	free_split(avclean);
	if (!avint || !check_is_int(i, avint) || !check_is_dup(i, avint))
		error_exit(NULL, avint);
	return (avint);
}

void	sort_5(t_stacks **head)
{
	simple(head);
}

char	*adaptive_mode(long *avint, t_stacks **head, int i)
{
	int	disorder;

	if (i == 2)
		sort_2(head);
	else if (i == 3)
		sort_3(head);
	else if (i <= 5)
		sort_5(head);
	else
	{
		disorder = get_disorder(i, avint);
		if (disorder < 2000)
			simple(head);
		else if (disorder < 5000)
			medium(head);
		else
			complexe(head);
	}
	return ("Adaptive");
}
