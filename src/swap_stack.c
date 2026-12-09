/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap_stack.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:29:26 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/09 18:04:15 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	swap_stack(t_stack **top, char *operations, char symbol)
{
	t_stack	*first;
	t_stack	*second;
	char	*ops;

	if (!top || !*top || !(*top)->next || !operations)
		return (0);
	ops = ft_strchr(operations, '$');
	if (!ops)
		return (0);
	first = *top;
	second = first->next;
	first->next = second->next;
	if (first->next)
		((t_stack *)first->next)->prev = first;
	first->prev = second;
	second->prev = NULL;
	second->next = first;
	(*top) = second;
	*ops = symbol;
	return (1);
}

int	sa(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (swap_stack((&(*stacks)->a), (*stacks)->operations, '1'));
}

int	sb(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (swap_stack((&(*stacks)->b), (*stacks)->operations, '2'));
}

int	ss(t_stacks **stacks)
{
	char	*ops;

	ops = NULL;
	if ((stacks && *stacks && (*stacks)->operations) && sa(stacks)
		&& sb(stacks))
	{
		ops = ft_strrchr((*stacks)->operations, '1');
		if (!ops)
			return (0);
		ops[0] = '3';
		ops[1] = '$';
		return (1);
	}
	return (0);
}
