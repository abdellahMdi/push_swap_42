/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:30 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/17 22:40:03 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stacks	*allocate_and_fill_list(long *avint)
{
	int	i;
	t_stacks	*head;
	size_t	size;
	size_t	n;
	
	head = ft_calloc(1, sizeof(t_stacks));
	if (!head)
		return (NULL);
	n = 0
	while (avint[n])
		n++;
	size = (2 * n) + (2 *((n * n) / 4));
	head->operations = malloc(size + 1);
	ft_memset(head->operations, '$', size);
	if (!head->operations)
		return (free(head), NULL);
	ft_memset(head->operations, '$', size);
	head->operations[size] = '\0';
	i = -1;
	while (++i < n)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	if (!head)
		error_exit(NULL, avint);
	return (head);
}

static void	free_split(char	**avclean)
{
	int	i;

	i = 0;
	while (avclean[i])
		free(avclean[i++]);
}

static void	error_exit(char **avclean, long *avint)
{
	if (avclean)
		free_split(avclean);
	free(avint);
	write(2, "Error\n", 6);
	exit(1);
}



void	check_invalid_args(int ac, char **av)
{
	int	i;
	int counter;

	i = 1;
	while (i < ac)
	{
		counter = 0;
		while ((av[i][counter] <= 13 && av[i][counter] >= 7) || av[i][counter] == ' ' || !av[i][counter])
		{
			if (!av[i][counter])
				error_exit(NULL, NULL);
			counter++;
		}
		i++;
	}
}

int **convert_args(int ac, char **av)
{
	int	i;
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
	if ( i == 0 || !check_input(i, avclean))
		error_exit(avclean, NULL);
	avint = convert_to_int(i, avclean);
	free_split(avclean);
	if (!check_is_int(i, avint) || !check_is_dup(i, avint))
		error_exit(NULL, avint);
	return (avint);
}

char	*adaptive_mode(int *avint, t_stacks	*head)
{
	int disorder;
	
	disorder = get_disorder(i, avint);
	if (disorder < 2000)
		simple(&head);
	else if (disorder < 5000)
		medium(&head);
	else
		complexe(&head);
	return ("Adaptive")
}

char	*choose_sorting(char **av, int *avint, t_stacks	*head)
{
	int	i;
	
	while (avint[i])
		i++;
	if (i == 2)
		sort_2(&head);
	else if (i == 3)
		sort_3(&head);
	else
	{
		if (!ft_strncmp(av[1], "--simple", 9) || !ft_strncmp(av[2], "--simple", 9))
			return (simple(&head));
		else if (!ft_strncmp(av[1], "--medium", 9) || !ft_strncmp(av[2], "--medium", 9))
			return (medium(&head));
		else if (!ft_strncmp(av[1], "--complex", 10) || !ft_strncmp(av[2], "--complex", 10))
			return (complexe(&head));
		else
			return (adaptive_mode(avint, head));
	}
}

void	push_swap(int ac, char **av)
{
	long	*avint;
	t_stacks	*head;
	char	strat;

	avint = convert_args(ac, av)
	head = allocate_and_fill_list(avint);
	strat = choose_sorting(av, avint, head);
	optimisation_rules(head->operations);
	if (ft_strncmp(av[1], "--bench", 8))
		print_operations(head->operations);
	else
		ft_bench(head, get_disorder(i, avint), strat);
	ft_lstclear(&head->a);
	ft_lstclear(&head->b);
	free(head->operations);
	free(head);
	free(avint);
}
