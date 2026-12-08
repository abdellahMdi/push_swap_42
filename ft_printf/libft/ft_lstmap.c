/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 09:18:27 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/08 13:13:47 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

stack	*ft_lstmap(stack *lst, void *(*f)(void *), void (*del)(void *))
{
	stack	*new_head;
	stack	*tmp;

	if (!f || !del || !lst)
		return (NULL);
	new_head = NULL;
	while (lst)
	{
		tmp = (stack *)malloc(sizeof(stack));
		if (!tmp)
		{
			ft_lstclear(&new_head, del);
			return (NULL);
		}
		tmp->num = f(lst->num);
		tmp->next = NULL;
		if (!new_head)
			new_head = tmp;
		else
			ft_lstadd_back(&new_head, tmp);
		lst = lst->next;
	}
	return (new_head);
}
