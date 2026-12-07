#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

#include <stdlib.h>
#include <unistd.h>
#include <stdio.h>
#include "../ft_printf/includes/ft_printf.h"

int	*convert_to_int(int ac, char **av);
float	get_disorder(int ac, int *av);
int	check_input(int ac, char **av);
int	check_is_dup(int ac, int *avint);

#endif
