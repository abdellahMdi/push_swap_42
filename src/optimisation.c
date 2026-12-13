/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   optimisation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 08:09:51 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/13 08:10:44 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char *direct_cancellation(char *str)
{
    int i;

    i = 0;
    while (str[i])
    {
        if ((str[i] == 'a' && str[i + 1] == 'b') || (str[i] == 'b' && str[i + 1] == 'a')
            || (str[i] == '4' && str[i + 1] == '7') || (str[i] == '7' && str[i + 1] == '4')
            || (str[i] == '5' && str[i + 1] == '8') || (str[i] == '8' && str[i + 1] == '5')
            || (str[i] == '6' && str[i + 1] == '9') || (str[i] == '9' && str[i + 1] == '6')
            || (str[i] == '3' && str[i + 1] == '3') || (str[i] == '2' && str[i + 1] == '2')
            || (str[i] == '1' && str[i + 1] == '1'))
        {
            str[i] = '$';
            str[i + 1] = '$';
        }
        i++;
    }
}

char *partial_cancellation(char *str)
{
    int i;

    i = 0;
    while (str[i])
    {
        if ((str[i] == '6' && str[i + 1] == '7') || (str[i] == '7' && str[i + 1] == '6'))
        {
            str[i] = '5';
            str[i + 1] = '$';
        }
        if ((str[i] == '6' && str[i + 1] == '8') || (str[i] == '8' && str[i + 1] == '6'))
        {
            str[i] = '4';
            str[i + 1] = '$';
        }
        if ((str[i] == '9' && str[i + 1] == '4') || (str[i] == '4' && str[i + 1] == '9'))
        {
            str[i] = '8';
            str[i + 1] = '$';
        }
        if ((str[i] == '9' && str[i + 1] == '5') || (str[i] == '5' && str[i + 1] == '9'))
        {
            str[i] = '7';
            str[i + 1] = '$';
        }
        if ((str[i] == '3' && str[i + 1] == '1') || (str[i] == '1' && str[i + 1] == '3'))
        {
            str[i] = '2';
            str[i + 1] = '$';
        }
        if ((str[i] == '3' && str[i + 1] == '2') || (str[i] == '2' && str[i + 1] == '3'))
        {
            str[i] = '1';
            str[i + 1] = '$';
        }
        i++;
    }
}

char *optimisation_rules(char *str)
{

}