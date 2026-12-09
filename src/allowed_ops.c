/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   allowed_ops.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/07 21:54:37 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/09 17:10:50 by mtraichl         ###   ########.fr       */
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

static int	push_stack(t_stack **from, t_stack **to, char *operations, char symbol)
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
