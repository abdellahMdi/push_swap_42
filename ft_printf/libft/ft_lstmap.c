/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstmap.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 09:18:27 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/08 17:50:39 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static t_stack	*ft_free_error(t_stack **head, t_stack *tmp, void *res,
		void (*del)(void *))
{
	free(tmp);
	if (res)
		del(res);
	ft_lstclear(head, del);
	return (NULL);
}

t_stack	*ft_lstmap(t_stack *lst, void *(*f)(void *), void (*del)(void *))
{
	t_stack	*new_head;
	t_stack	*tmp;
	void	*res;

	if (!f || !del || !lst)
		return (NULL);
	new_head = NULL;
	while (lst)
	{
		res = f((void *)&(lst->num));
		tmp = (t_stack *)malloc(sizeof(t_stack));
		if (!tmp || !res)
			return (ft_free_error(&new_head, tmp, res, del));
		tmp->num = *(long *)res;
		free(res);
		tmp->next = NULL;
		ft_lstadd_back(&new_head, tmp);
		lst = lst->next;
	}
	return (new_head);
}
