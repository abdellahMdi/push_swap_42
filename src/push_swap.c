/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:30 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/20 21:20:36 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_split(char **avclean)
{
	int	i;

	i = -1;
	while (avclean[++i])
		free(avclean[i]);
	free(avclean);
}

void	error_exit(char **avclean, long *avint)
{
	if (avclean)
		free_split(avclean);
	free(avint);
	write(2, "Error\n", 6);
	exit(1);
}

static t_stacks	*allocate_and_fill_list(long *avint, int n)
{
	int			i;
	t_stacks	*head;
	size_t		size;

	head = ft_calloc(1, sizeof(t_stacks));
	if (!head)
		error_exit(NULL, avint);
	size = (2 * n) + ((n * n) / 2);
	head->operations = malloc(size + 1);
	if (!head->operations)
		return (head);
	ft_memset(head->operations, '$', size);
	head->operations[size] = '\0';
	i = -1;
	while (++i < n)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	return (head);
}

void	check_invalid_args(int ac, char **av)
{
	int	i;
	int	counter;

	i = 1;
	while (i < ac)
	{
		counter = 0;
		while ((av[i][counter] <= 13 && av[i][counter] >= 7)
			|| av[i][counter] == ' ' || !av[i][counter])
		{
			if (!av[i][counter])
				error_exit(NULL, NULL);
			counter++;
		}
		i++;
	}
}

char	*choose_sorting(char **av, long *avint, t_stacks **head, char **avclean)
{
	int	i;

	i = 0;
	while (avclean[i])
		i++;
	if (i > 3)
	{
		if (!ft_strncmp(av[1], "--simple", 9) || !ft_strncmp(av[2], "--simple",
				9))
			return (simple(head));
		else if (!ft_strncmp(av[1], "--medium", 9) || !ft_strncmp(av[2],
				"--medium", 9))
			return (medium(head));
		else if (!ft_strncmp(av[1], "--complex", 10) || !ft_strncmp(av[2],
				"--complex", 10))
			return (complexe(head));
	}
	return (adaptive_mode(avint, head, i));
}

void	push_swap(int ac, char **av)
{
	long		*avint;
	t_stacks	*head;
	char		*strat;
	char		**avclean;
	int			i;

	i = 0;
	avint = convert_args(ac, av);
	avclean = string_handler(ac, av);
	while (avclean && avclean[i])
		i++;
	head = allocate_and_fill_list(avint, i);
	if (head && head->operations && avclean && i > 1)
	{
		strat = choose_sorting(av, avint, &head, avclean);
		optimisation_rules(head->operations);
		if (ft_strncmp(av[1], "--bench", 8))
			print_operations(head->operations);
		else
			ft_bench(&head, get_disorder(i, avint), strat);
	}
	ft_lstclear(&head->a);
	ft_lstclear(&head->b);
	free(head->operations);
	free(head);
	free(avint);
	free_split(avclean);
}
