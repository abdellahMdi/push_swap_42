/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 23:16:43 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/08 23:16:55 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "../ft_printf/includes/ft_printf.h"

/* this comment will be deleted later
==============================================
in the string you we're going to allocate we'll give the following symbols to the the rules to store them in one byte
as the string gr_stacks->operations so each time we apply a rule on any stack we add its symbol to the string;
and the symboles of each rule are the following:
'1' : sa;
'2' : sb;
'3' : ss;
'4' : ra;
'5' : rb;
'6' : rr;
'7' : rra;
'8' : rrb;
'9' : rrr;
'a' : pa;
'b' : pb;
==============================================
*/

typedef struct lists
{
    stack *a;
    stack *b;
    char *operations;
} gr_stacks;


int	*convert_to_int(int ac, char **av);
float	get_disorder(int ac, int *av);
int	check_input(int ac, char **av);
int	check_is_dup(int ac, int *avint);
int ra(gr_stacks **stacks);
int rb(gr_stacks **stacks);
int rr(gr_stacks **stacks);

#endif
