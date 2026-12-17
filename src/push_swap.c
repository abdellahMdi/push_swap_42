/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:30 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/17 17:20:10 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stacks	*allocate_and_fill_list(t_stacks *head, long *avint, int ac)
{
	int	i;
	size_t	size;
	size_t	n;
	
	head = ft_calloc(1, sizeof(t_stacks));
	if (!head)
		return (NULL);
	n = ac;
	size = (2 * n) + (2 *((n * n) / 4));
	head->operations = malloc(size + 1);
	ft_memset(head->operations, '$', size);
	if (!head->operations)
		return (free(head), NULL);
	ft_memset(head->operations, '$', size);
	head->operations[size] = '\0';
	i = -1;
	while (++i < ac)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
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



void	check_input1(int ac, char **av)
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

void	push_swap(int ac, char **av)
{
	float	disorder;
	long	*avint;
	t_stacks	*head;
	char	**avclean;
	int	i;

	if (ac < 2)
		exit(0);
	head = NULL;
	i = 0;
	check_input1(ac, av);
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
	head = allocate_and_fill_list(NULL, avint, i);
	if (!head)
		error_exit(NULL, avint);
	if (i == 2)
		sort_2(&head);
	else if (i == 3)
		sort_3(&head);
	else
	{
		disorder = get_disorder(ac, avint);
		if (disorder < 0.2)
			simple(&head);
		else if (disorder < 0.5)
			medium(&head);
		else
			complexe(&head);
	}
	ft_lstclear(&head->a);
	ft_lstclear(&head->b);
	free(head->operations);
	free(head);
	free(avint);
}
