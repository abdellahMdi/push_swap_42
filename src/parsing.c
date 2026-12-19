/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:44:33 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/19 14:44:34 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char	**string_handler(int ac, char **av)
{
	char	*str;
	char	*temp;
	char	**tmp;
	size_t	i;
	char	*set;

	i = 1;
	if (av[1] && !ft_strncmp(av[1], "--bench", 8))
		i++;
	if (av[i] && (!ft_strncmp(av[i], "--simple", 9) || !ft_strncmp(av[i],
				"--medium", 9) || !ft_strncmp(av[i], "--complex", 10)
			|| !ft_strncmp(av[i], "--adaptive", 11)))
		i++;
	if (i >= (size_t)ac)
		return (NULL);
	str = ft_strdup(av[i++]);
	while (i < (size_t)ac && str)
	{
		temp = str;
		str = ft_strjoin(str, " ");
		free(temp);
		if (str)
		{
			temp = str;
			str = ft_strjoin(str, av[i++]);
			free(temp);
		}
	}
	if (!str)
		return (NULL);
	set = " \n\t\a\b\v\f\r";
	tmp = ft_split(str, set);
	free(str);
	return (tmp);
}
