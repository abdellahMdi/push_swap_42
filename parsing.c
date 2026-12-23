/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:44:33 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/22 15:12:23 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static char	*join_args(int ac, char **av, int i)
{
	char	*str;
	char	*temp;

	str = ft_strdup(av[i++]);
	while (i < ac && str)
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
	return (str);
}

char	**string_handler(int ac, char **av)
{
	char	*str;
	char	**tmp;
	int		i;

	i = 1;
	if (av[1] && !ft_strncmp(av[1], "--bench", 8))
		i++;
	if (av[i] && (!ft_strncmp(av[i], "--simple", 9) || !ft_strncmp(av[i],
				"--medium", 9) || !ft_strncmp(av[i], "--complex", 10)
			|| !ft_strncmp(av[i], "--adaptive", 11)))
		i++;
	if (i >= ac)
		return (NULL);
	str = join_args(ac, av, i);
	if (!str)
		return (NULL);
	tmp = ft_split(str, " \n\t\a\b\v\f\r");
	free(str);
	return (tmp);
}

void	free_all_man(t_stacks *head, long *avint, char **avclean)
{
	free_split(avclean);
	free(avint);
	if (!head)
		return ;
	ft_lstclear(&head->a);
	ft_lstclear(&head->b);
	free(head->operations);
	free(head);
}
