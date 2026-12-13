/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:49 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/13 07:58:50 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	print_list_a(t_stacks *tmp)
{
	t_stack	*a;

	a = tmp->a;
	while (a)
	{
		printf("%ld\n", a->num);
		a = a->next;
	}
}

int	main(int ac, char **av)
{
	
	push_swap(ac, av);
}
