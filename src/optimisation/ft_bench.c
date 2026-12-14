/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bench.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:37:33 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/13 10:54:48 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int ft_calc_ops(char *str)
{
    int count;
    int i;

    if (!str)
        return (0);
    i = 0;
    count = 0;
    while ((str[i] >= 49 && str[i] <= 57) || str[i] == 'a' || str[i] == 'b')
    {
        count++;
        i++;
    }
    if (str[i] != '$' && str[i] != '\0')
        return (0);
    return (count);
}

int ft_calc_symbol(char *str, char c)
{
    int count;
    int i;

    if (!str || c == 0)
        return (0);
    i = 0;
    while (str[i])
    {
        if (str[i] == c)
            count++;
        i++;
    }
    if (str[i] != '$' && str[i] == '\0')
        return (0);
    return (count);
}

char *ft_complexity(int disorder, char strat)
{
    if (strat == "Adaptive")
    {
        if (disorder >= 500)
            return ("nlog(n)");
        else if (disorder >= 200)
            return ("n\u221An");
        else
            return ("n\u00b2");
    }
    else if (strat == "Simple")
        return ("n\u00b2");
    else if (strat == "Medium")
        return ("n\u221An");
    else if (strat == "Complex")
        return ("nlog(n)");
    else
        return (NULL);
}
void ft_bench(t_stacks **stacks, int disorder,char *strat)
{
    char *simbol;
    if (stacks == NULL || (*stacks) == NULL || disorder > 1000 || strat == NULL)
        return ;
    ft_printf("[bench] disorder:  %d.%d%%", (disorder / 100),(disorder % 100));
    ft_printf("[bench] strategy: %s / %s", strat, ft_complexity(disorder, strat));
    ft_printf("[bench] total_ops: %i", ft_calc_ops((*stacks)->operations));
    ft_printf("[bench] sa:\t%i sb:\t%i ss:\t%i pa:\t%i pb:\t%i", ft_calc_symbol((*stacks)->operations, '1'), ft_calc_symbol((*stacks)->operations, '2'), ft_calc_symbol((*stacks)->operations, '3'), ft_calc_symbol((*stacks)->operations, 'a'), ft_calc_symbol((*stacks)->operations, 'b'));
    ft_printf("[bench] ra:\t%i rb:\t%i rr:\t%i rra:\t%i rrb:\t%i rrr:\t%i", ft_calc_symbol((*stacks)->operations, '4'), ft_calc_symbol((*stacks)->operations, '5'), ft_calc_symbol((*stacks)->operations, '6'), ft_calc_symbol((*stacks)->operations, '7'), ft_calc_symbol((*stacks)->operations, '8'), ft_calc_symbol((*stacks)->operations, '9'));
}