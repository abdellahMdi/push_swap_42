/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   adaptive.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:43:34 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/19 17:52:13 by mtraichl         ###   ########.fr       */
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

char	*adaptive_mode(long *avint, t_stacks **head, int i)
{
	int	disorder;

	if (i == 2)
		sort_2(head);
	else if (i == 3)
		sort_3(head);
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

char	*operation_fusion(char *str)
{
	char	c;
	int		i;
	int		rm;

	i = 0;
	while (str[i] && str[i + 1] && str[i] != '$' && str[i + 1] != '$')
	{
		c = str[i];
		if ((str[i] == '4' && str[i + 1] == '5') || (str[i] == '5' && str[i
				+ 1] == '4'))
			str[i] = '6';
		else if ((str[i] == '7' && str[i + 1] == '8') || (str[i] == '8' && str[i
				+ 1] == '7'))
			str[i] = '9';
		else if ((str[i] == '1' && str[i + 1] == '2') || (str[i] == '2' && str[i
				+ 1] == '1'))
			str[i] = '3';
		if (str[i] != c)
		{
			rm = ft_calc_ops(&str[i + 2]);
			ft_memmove((void *)&(str[i + 1]), (void *)&(str[i + 2]), rm);
			ft_memset(&str[i + rm + 1], '$', 1);
		}
		i++;
	}
	return (str);
}

char	*push_reductions(char *str)
{
	char	c;
	int		i;
	int		rm;

	i = 0;
	while (str[i] && str[i + 1] && str[i + 2] && str[i] != '$' && str[i
		+ 1] != '$' && str[i + 2] != '$')
	{
		c = str[i];
		if (str[i] == '4' && str[i + 1] == 'b' && str[i + 2] == '7')
		{
			str[i] = '1';
			str[i + 1] = 'b';
		}
		else if (str[i] == '5' && str[i + 1] == 'a' && str[i + 2] == '8')
		{
			str[i] = '2';
			str[i + 1] = 'a';
		}
		else if (str[i] == '4' && str[i + 1] == 'a' && str[i + 2] == '7')
		{
			str[i] = 'a';
			str[i + 1] = '1';
		}
		else if (str[i] == '5' && str[i + 1] == 'b' && str[i + 2] == '8')
		{
			str[i] = 'b';
			str[i + 1] = '2';
		}
		if (str[i] != c)
		{
			rm = ft_calc_ops(&str[i + 3]);
			ft_memmove((void *)&(str[i + 2]), (void *)&(str[i + 3]), rm);
			ft_memset(&str[i + rm + 2], '$', 1);
			i--;
		}
		i++;
	}
	return (str);
}
