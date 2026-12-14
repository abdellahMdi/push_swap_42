/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:30 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/14 12:38:22 by mtraichl         ###   ########.fr       */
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
	// head->operations[size + 1] = 0;
	i = -1;
	while (++i < ac - 1)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	return (head);
}

void	no_free(void *content)
{
	(void)content;
}

void	push_swap(int ac, char **av)
{
	double	disorder;
	long	*avint;
	t_stacks	*head;

	head = NULL;
	if (!check_input(ac, av))
		exit(1);
	avint = convert_to_int(ac, av);	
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
		// // printf("disorder is : [%.2f]\n", disorder);
    	// if (disorder < 0.2)
		// 	simple(&head);
		// else if (disorder < 0.5)
			medium(&head);
		// else
		// 	complex(&head);
	}
	ft_lstclear(&head->a, no_free);
	ft_lstclear(&head->b, no_free);
	free(head->operations);
	free(head);
	free(avint);
}
