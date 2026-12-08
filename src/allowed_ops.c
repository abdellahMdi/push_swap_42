/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allowed_ops.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 21:54:37 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/08 00:19:57 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "includes/push_swap.h"

static int	rotate_stack(stack **top, char *operations, char symbol)
{
	stack	*first;
	stack	*last;
	char	*ops;

	if (!top || !*top || !(*top)->next || !operations )
		return (0);
	ops = ft_strchr(operations, '$');
	if (!ops)
		return (0);
	first = *top;
	*top = first->next;
	(*top)->prev = NULL;
	last = *top;
	while (last->next)
		last = last->next;
	last->next = first;
	first->prev = last;
	first->next = NULL;
	*ops = symbol;
	return (1);
}

int ra(gr_stacks **stacks)
{
    if (!stacks || !(*stacks))
        return (0);
    return (rotate_stack(&(*stacks)->a, (*stacks)->operations, '4'));
}

int rb(gr_stacks **stacks)
{
    if (!stacks || !(*stacks))
        return (0);
    return (rotate_stack(&(*stacks)->b, (*stacks)->operations, '5'));
}

int rr(gr_stacks **stacks)
{
    char *ops;
    
    ops = NULL;
    if ((stacks && *stacks && (*stacks)->operations) && ra(stacks) && rb(stacks))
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

static int swap_node(stack **top, char *operations, char symbol)
{
    stack	*first;
	stack	*second;
	char	*ops;

	if (!top || !*top || !(*top)->next || !operations )
		return (0);
	ops = ft_strchr(operations, '$');
	if (!ops)
		return (0);
	first = *top;
    *top = (*top)->next;
    first->prev = *top;
    (*top)->prev = NULL;
    // NOT FINISHED YET 
    // I'LL DO ALL THE RULES SO TAKE CARE OF STH ELSE AND TRY TO UNDERSTAND THE CODE FIRST
    
}

int sa(gr_stacks **stacks)
{
    
}