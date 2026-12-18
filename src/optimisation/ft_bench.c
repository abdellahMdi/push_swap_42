/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bench.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/12 15:37:33 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/18 16:17:28 by abdemahm         ###   ########.fr       */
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

    count = 0;
    if (!str || c == 0)
        return (0);
    i = 0;
    while (str[i] && str[i] != '$')
    {
        if (str[i] == c)
            count++;
        i++;
    }
    if (str[i] != '$' && str[i] != '\0')
        return (0);
    return (count);
}

char *ft_complexity(int disorder, char *strat)
{
    if (!ft_strncmp(strat, "Adaptive", 9))
    {
        if (disorder >= 5000)
            return ("nlog(n)");
        else if (disorder >= 2000)
            return ("n\u221An");
        else
            return ("n\u00b2");
    }
    else if (!ft_strncmp(strat,"Simple", 7))
        return ("n\u00b2");
    else if (!ft_strncmp(strat, "Medium", 7))
        return ("n\u221An");
    else if (!ft_strncmp(strat, "Complex", 8))
        return ("nlog(n)");
    else
        return (NULL);
}

void check_char(char c)
{
	if (c == '1')
			ft_printf("sa\n");
		else if (c == '2')
			ft_printf("sb\n");
		else if (c == '3')
			ft_printf("ss\n");
		else if (c == '4')
			ft_printf("ra\n");
		else if (c == '5')
			ft_printf("rb\n");
		else if (c == '6')
			ft_printf("rr\n");
		else if (c == '7')
			ft_printf("rra\n");
		else if (c == '8')
			ft_printf("rrb\n");
		else if (c == '9')
			ft_printf("rrr\n");
		else if (c == 'a')
			ft_printf("pa\n");
		else if (c == 'b')
			ft_printf("pb\n");
		else
			ft_printf("error\n");
}

void print_operations(char *str)
{
	int i;

	i = 0;
	while (str[i] && str[i] != '$')
	{
		check_char(str[i]);
		i++;
	}
}

void ft_bench(t_stacks **stacks, int disorder,char *strat)
{
    if (stacks == NULL || (*stacks) == NULL || disorder > 10000 || strat == NULL)
        return ;
    ft_printf("[bench] disorder:  %d.%d%%\n", (disorder / 100),(disorder % 100));
    ft_printf("[bench] strategy: %s / %s\n", strat, ft_complexity(disorder, strat));
    ft_printf("[bench] total_ops: %i\n", ft_calc_ops((*stacks)->operations));
    ft_printf("[bench] sa: %-5isb: %-5iss: %-5ipa: %-5ipb: %-5i\n", ft_calc_symbol((*stacks)->operations, '1'), ft_calc_symbol((*stacks)->operations, '2'), ft_calc_symbol((*stacks)->operations, '3'), ft_calc_symbol((*stacks)->operations, 'a'), ft_calc_symbol((*stacks)->operations, 'b'));
    ft_printf("[bench] ra: %-5irb: %-5irr: %-5irra: %-5irrb: %-5irrr: %-5i\n", ft_calc_symbol((*stacks)->operations, '4'), ft_calc_symbol((*stacks)->operations, '5'), ft_calc_symbol((*stacks)->operations, '6'), ft_calc_symbol((*stacks)->operations, '7'), ft_calc_symbol((*stacks)->operations, '8'), ft_calc_symbol((*stacks)->operations, '9'));
}
