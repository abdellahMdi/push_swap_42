/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:13 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/17 14:25:45 by mtraichl         ###   ########.fr       */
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

typedef struct s_stacks
{
    t_stack	*a;
    t_stack	*b;
    char	*operations;
} t_stacks;

typedef struct s_chunks
{
    size_t  min;
    size_t  max;
}   t_chunks;

    // get disorder
long	*convert_to_int(int ac, char **av);
float	get_disorder(int ac, long *av);

    //check inputs
int	check_input(int ac, char **av);
int	check_is_dup(int ac, long *avint);
int	check_is_int(int ac, long *avint);
char **string_handler(int ac, char **av);

    //all the algo
void	simple(t_stacks **head);
void    medium(t_stacks **head);
void    complexe(t_stacks **head);

    // push_swap && sorting
void	    push_swap(int ac, char **av);
t_chunks    **chunks_create(size_t n, size_t number_of_chunks);
void	    set_index(t_stacks **head);
void	    chunks_sort(t_stacks **head);
void        sort_2(t_stacks **head);
void        sort_3(t_stacks **head);

//rules

int	pa(t_stacks **stacks);
int	pb(t_stacks **stacks);
int	rra(t_stacks **stacks);
int	rrb(t_stacks **stacks);
int	rrr(t_stacks **stacks);
int	ra(t_stacks **stacks);
int	rb(t_stacks **stacks);
int	rr(t_stacks **stacks);
int	sa(t_stacks **stacks);
int	sb(t_stacks **stacks);
int	ss(t_stacks **stacks);

#endif
