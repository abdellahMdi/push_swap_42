/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_2.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 06:33:21 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/13 06:38:01 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    sort_2(t_stacks **head)
{
    t_stack *tmp;

    tmp = (*head)->a->next;
    if ((*head)->a->num > tmp->num)
    {
        sa(head);
        ft_printf("sa");
    }
}