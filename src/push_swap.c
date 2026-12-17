/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:30 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/17 14:56:29 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

t_stacks	*allocate_and_fill_list(t_stacks *head, long *avint, int ac)
{
	int	i;
	size_t	size;
	size_t	n;
	
	head = malloc(sizeof(t_stacks));
	if (!head)
		return (NULL);
	n = ac - 1;
	size = (2 * n) + (2 *((n * n) / 4));
	head->operations = malloc(size + 1);
	ft_memset(head->operations, '$', size);
	i = -1;
	while (++i < ac - 1)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	return (head);
}

void	push_swap(int ac, char **av)
{
	double	disorder;
	long	*avint;
	t_stacks	*head;
	char	**avclean;
	int	i;

	if (ac < 2)
		exit(1);
	i = 0;
	head = NULL;
	avclean = string_handler(ac, av);
	while (avclean[i])
		i++;
	if (!check_input(i, avclean))
		exit(1);
	avint = convert_to_int(i, avclean);	
	if (!check_is_int(ac, avint) || !check_is_dup(ac, avint))
	{
		free(avint);
		exit(1);
	}
	head = allocate_and_fill_list(head, avint, ac);
	if (ac == 3)
		sort_2(&head);
	else if (ac == 4)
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
