/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstnew.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 09:18:59 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/08 12:03:07 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

stack	*ft_lstnew(int num)
{
	stack	*head;

	head = (stack *)malloc(sizeof(stack));
	if (!head)
		return (NULL);
	head->num = num;
	head->next = NULL;
	head->prev = NULL;
	return (head);
}
