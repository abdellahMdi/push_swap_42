/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate_stack.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:28:00 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/09 18:04:24 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	rotate_stack(t_stack **top, char *operations, char symbol)
{
	t_stack	*lst;
	char	*ops;

	if (!top || !*top || !(*top)->next || !operations)
		return (0);
	ops = ft_strchr(operations, '$');
	if (!ops)
		return (0);
	lst = *top;
	*top = lst->next;
	(*top)->prev = NULL;
	lst->next = NULL;
	ft_lstadd_back(top, lst);
	*ops = symbol;
	return (1);
}

int	ra(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (rotate_stack((&(*stacks)->a), (*stacks)->operations, '4'));
}

int	rb(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (rotate_stack((&(*stacks)->b), (*stacks)->operations, '5'));
}

int	rr(t_stacks **stacks)
{
	char	*ops;

	ops = NULL;
	if ((stacks && *stacks && (*stacks)->operations) && ra(stacks)
		&& rb(stacks))
	{
		ops = ft_strrchr((*stacks)->operations, '4');
		if (!ops)
			return (0);
		ops[0] = '6';
		ops[1] = '$';
		return (1);
	}
	return (0);
}
