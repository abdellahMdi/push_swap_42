/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:25:23 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/19 14:44:37 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

static int	push_stack(t_stack **from, t_stack **to, char *operations,
		char symbol)
{
	t_stack	*lst;
	char	*ops;

	if (!from || !*from || !to || !operations)
		return (0);
	ops = ft_strchr(operations, '$');
	if (!ops)
		return (0);
	lst = *from;
	*from = (*from)->next;
	if (*from)
		(*from)->prev = NULL;
	ft_lstadd_front(to, lst);
	*ops = symbol;
	return (1);
}

int	pa(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (push_stack((&(*stacks)->b), (&(*stacks)->a), (*stacks)->operations,
			'a'));
}

int	pb(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (push_stack((&(*stacks)->a), (&(*stacks)->b), (*stacks)->operations,
			'b'));
}
