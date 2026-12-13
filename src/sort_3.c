/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sort_3.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 06:38:56 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/13 07:13:36 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void    sort_3(t_stacks **head)
{
    t_stack *node2;
    t_stack *node3;
    t_stack *node1;
    node1 = (*head)->a;
    node2 = (*head)->a->next;
    node3 = node2->next;

    if (node1->num > node2->next)
    {
        if (node2->num > node3->num)
        {
            ra(head);
            ft_printf("ra\n");
            sa(head);
            ft_printf("sa\n");
        }
        else if (node3->num > node1->num)
        {
            sa(head);
            ft_printf("sa\n");
        }
        else
        {
            ra(head);
            ft_printf("ra\n");
        }
    }
    else
    {
        if (node2->num > node3->num)
        {
            rra(head);
            ft_printf("rra\n");
            sa(head);
            ft_printf("sa\n");
        }
    }
}