/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_ops.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 20:47:11 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/22 09:54:00 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	free_and_error(t_operations *ops, char *str)
{
	t_operations	*lst;

	free(str);
	get_next_line(-2);
	while (ops)
	{
		lst = ops->next;
		free(ops);
		ops = lst;
	}
	write(2, "Error\n", 6);
	exit(1);
}

char	*check_operation(char *str)
{
	if (!ft_strncmp(str, "sa\n", 5) || !ft_strncmp(str, "sb\n", 5)
		|| !ft_strncmp(str, "ss\n", 5) || !ft_strncmp(str, "ra\n", 5)
		|| !ft_strncmp(str, "rb\n", 5) || !ft_strncmp(str, "rr\n", 5)
		|| !ft_strncmp(str, "rra\n", 6) || !ft_strncmp(str, "rrb\n", 6)
		|| !ft_strncmp(str, "rrr\n", 6) || !ft_strncmp(str, "pa\n", 5)
		|| !ft_strncmp(str, "pb\n", 5))
	{
		return (str);
	}
	free(str);
	return (NULL);
}

t_operations	*create_op_node(char *operation, t_operations *s)
{
	t_operations	*new;

	if (!operation)
		free_and_error(s, operation);
	new = malloc(sizeof(t_operations));
	if (!new)
		free_and_error(s, operation);
	new->prev = NULL;
	new->next = NULL;
	new->c1 = operation[0];
	new->c2 = operation[1];
	if (operation[2] == 'a' || operation[2] == 'b' || operation[2] == 'r')
		new->c3 = operation[2];
	else
		new->c3 = '0';
	free(operation);
	return (new);
}

t_operations	*op_addback(t_operations **lst, t_operations *new)
{
	t_operations	*last;

	if (!new)
		return (*lst);
	last = *lst;
	if (*lst)
	{
		while (last->next)
			last = last->next;
		last->next = new;
		if (new)
			new->prev = last;
	}
	else
		*lst = new;
	return (*lst);
}

int	read_op(t_operations **ops)
{
	char			*line;
	t_operations	*node;

	*ops = NULL;
	line = get_next_line(0);
	while (line)
	{
		line = check_operation(line);
		node = NULL;
		if (line)
			node = create_op_node(line, *ops);
		if (!node)
		{
			get_next_line(-2);
			return (0);
		}
		op_addback(ops, node);
		line = get_next_line(0);
	}
	return (1);
}
