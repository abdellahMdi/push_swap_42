/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reverse_rotate_stack.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 16:26:34 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/09 18:04:35 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/push_swap.h"

static int	reverse_rotate_stack(t_stack **top, char *operations, char symbol)
{
	t_stack	*lst;
	t_stack	*before_lst;
	char	*ops;

	if (!top || !*top || !(*top)->next || !operations)
		return (0);
	ops = ft_strchr(operations, '$');
	if (!ops)
		return (0);
	lst = ft_lstlast(*top);
	before_lst = lst->prev;
	ft_lstadd_front(top, lst);
	before_lst->next = NULL;
	*ops = symbol;
	return (1);
}

int	rra(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (reverse_rotate_stack((&(*stacks)->a), (*stacks)->operations, '7'));
}

int	rrb(t_stacks **stacks)
{
	if (!stacks || !(*stacks))
		return (0);
	return (reverse_rotate_stack((&(*stacks)->b), (*stacks)->operations, '8'));
}

int	rrr(t_stacks **stacks)
{
	char	*ops;

	ops = NULL;
	if ((stacks && *stacks && (*stacks)->operations) && rra(stacks)
		&& rrb(stacks))
	{
		ops = ft_strrchr((*stacks)->operations, '7');
		if (!ops)
			return (0);
		ops[0] = '9';
		ops[1] = '$';
		return (1);
	}
	return (0);
}