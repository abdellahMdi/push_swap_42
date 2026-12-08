/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_lstdelone.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/22 09:17:09 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/08 13:08:31 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_lstdelone(stack *lst, void (*del)(void *))
{
	if (!lst || !del)
		return ;
	del(lst->num);
	free(lst);
}
