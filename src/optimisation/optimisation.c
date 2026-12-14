/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   optimisation.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 08:09:51 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/13 13:14:42 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

char *direct_cancellation(char *str)
{
    int i;
    int rm;

    i = 0;
    while (str[i] && str[i] != '$' && str[i + 1] && str[i + 1] != '$')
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
            rm = ft_calc_ops(&str[i + 2]);
            ft_memmove((void *)&(str[i]), (void *)&(str[i + 2]), rm);
            ft_memset(&str[i + rm], '$', 2);
            i--;
        }
        i++;
    }
    return (str);
}

static char *opt_cases(char *str, int *i)
{
    char c;
    int rm;

    c = str[*i];
    if ((str[*i] == '6' && str[*i + 1] == '7') || (str[*i] == '7' && str[*i + 1] == '6'))
        str[*i] = '5';
    else if ((str[*i] == '6' && str[*i + 1] == '8') || (str[*i] == '8' && str[*i + 1] == '6'))
        str[*i] = '4';
    else if ((str[*i] == '9' && str[*i + 1] == '4') || (str[*i] == '4' && str[*i + 1] == '9'))
        str[*i] = '8';
    else if ((str[*i] == '9' && str[*i + 1] == '5') || (str[*i] == '5' && str[*i + 1] == '9'))
        str[*i] = '7';
    else if ((str[*i] == '3' && str[*i + 1] == '1') || (str[*i] == '1' && str[*i + 1] == '3'))
        str[*i] = '2';
    else if ((str[*i] == '3' && str[*i + 1] == '2') || (str[*i] == '2' && str[*i + 1] == '3'))
        str[*i] = '1';
    if (str[*i] != c)
    {
        rm = ft_calc_ops(&str[*i + 2]);
        ft_memmove((void *)&(str[*i + 1]), (void *)&(str[*i + 2]), rm);
        ft_memset(&str[*i + rm + 1], '$', 1);
        (*i)--;
    }
    return (str);
}

char *partial_cancellation(char *str)
{
    int i;

    i = 0;
    while (str[i] && str[i + 1] && str[i] != '$' && str[i + 1] != '$')
    {
        str = opt_cases(str, &i);
        i++;
    }
    return (str);
}

char *operation_fusion(char *str)
{
    char c;
    int i;
    int rm;

    i = 0;
    while (str[i] && str[i + 1] && str[i] != '$' && str[i + 1] != '$')
    {
        c = str[i];
        if ((str[i] == '4' && str[i + 1] == '5') || (str[i] == '5' && str[i + 1] == '4'))
            str[i] = '6';
        else if ((str[i] == '7' && str[i + 1] == '8') || (str[i] == '8' && str[i + 1] == '7'))
            str[i] = '9';
        else if ((str[i] == '1' && str[i + 1] == '2') || (str[i] == '2' && str[i + 1] == '1'))
            str[i] = '3';
        if (str[i] != c)
        {
            rm = ft_calc_ops(&str[i + 2]);
            ft_memmove((void *)&(str[i + 1]), (void *)&(str[i + 2]), rm);
            ft_memset(&str[i + rm + 1], '$', 1);
        }
        i++;
    }
    return (str);
}

char *push_reductions(char *str)
{
    char c;
    int i;
    int rm;

    i = 0;
    while (str[i] && str[i + 1] && str[i + 2] && str[i] != '$' && str[i + 1] != '$' && str[i + 2] != '$')
    {
        c = str[i];
        if (str[i] == '4' && str[i + 1] == 'b' && str[i + 2] == '7')
        {
            str[i] = '1';
            str[i + 1] = 'b';
        }
        else if (str[i] == '5' && str[i + 1] == 'a' && str[i + 2] == '8')
        {
            str[i] = '2';
            str[i + 1] = 'a';
        }
        else if (str[i] == '4' && str[i + 1] == 'a' && str[i + 2] == '7')
        {
            str[i] = 'a';
            str[i + 1] = '1';
        }
        else if (str[i] == '5' && str[i + 1] == 'b' && str[i + 2] == '8')
        {
            str[i] = 'b';
            str[i + 1] = '2';
        }
        if (str[i] != c)
        {
            rm = ft_calc_ops(&str[i + 3]);
            ft_memmove((void *)&(str[i + 2]), (void *)&(str[i + 3]), rm);
            ft_memset(&str[i + rm + 2], '$', 1);
            i--;
        }
        i++;
    }
    return (str);
}

char *multi_push_reductions(char *str)
{
    char c;
    int i;
    int rm;

    i = 0;
    while (str[i] && str[i + 1] && str[i + 2] && str[i + 3] && str[i + 4] && str[i] != '$' && str[i + 1] != '$' && str[i + 2] != '$' && str[i + 3] != '$' && str[i + 4] != '$')
    {
        c = str[i];
        if (str[i] == 'b' && str[i + 1] == 'b' && str[i + 2] == '2' && str[i + 3] == 'a' && str[i + 4] == 'a')
            str[i] = '1';
        else if (str[i] == 'a' && str[i + 1] == 'a' && str[i + 2] == '1' && str[i + 3] == 'b' && str[i + 4] == 'b')
            str[i] = '2';
        if (str[i] != c)
        {
            rm = ft_calc_ops(&str[i + 5]);
            ft_memmove((void *)&(str[i + 1]), (void *)&(str[i + 5]), rm);
            ft_memset(&str[i + rm + 1], '$', 4);
            i--;
        }
        i++;
    }
    return (str);
}

char *optimisation_rules(char *str)
{
    int old_len;
    int new_len;

    if (!str)
        return(NULL);
    old_len = 0;
    new_len = 1;
    while (new_len != old_len)
    {
        old_len = ft_calc_ops(str);
        str = direct_cancellation(str);
        str = partial_cancellation(str);
        str = push_reductions(str);
        str = multi_push_reductions(str);
        str = operation_fusion(str);
        new_len = ft_calc_ops(str);
    }
    return (str);
}