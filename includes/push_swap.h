/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 07:58:13 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/20 03:12:32 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <stdlib.h>
#include <unistd.h>
#include <limits.h>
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

typedef struct s_operations
{
    struct s_operations    *prev;
    struct s_operations    *next;
    char    c1;
    char    c2;
    char    c3;
} t_operations;

    //chunk_sort
    int	ft_sqrt(int nb);

    // bench
    void print_operations(char *str);
    void ft_bench(t_stacks **stacks, int disorder,char *strat);

    //exit
    void	free_split(char	**avclean);
    void	error_exit(char **avclean, long *avint);

    // get disorder
long    *convert_to_int(int ac, char **av);
int get_disorder(int ac, long *av);

    //optimisation
char *operation_fusion(char *str);
char *push_reductions(char *str);
int ft_calc_ops(char *str);
char *optimisation_rules(char *str);
char	get_reduction(char *s);

    // convert_args
long    *convert_args(int ac, char **av);
int	ft_atoi_safe(const char *s, long *out);

    //check inputs
int	check_input(int ac, char **av);
int	check_is_dup(int ac, long *avint);
int	check_is_int(int ac, long *avint);
char **string_handler(int ac, char **av);
void	check_invalid_args(int ac, char **av);

    //all the algo
char	*simple(t_stacks **head);
char	*medium(t_stacks **head);
char	*complexe(t_stacks **head);
char	*adaptive_mode(long *avint, t_stacks **head, int i);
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


//checker functions

void	checker_push_swap(int ac, char **av);
char *verify_if_sorted(t_stacks *head);
void sorte_using_ops(t_stacks *head, t_operations *operations);
t_operations *read_op(void);

#endif
