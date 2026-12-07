#include "push_swap.h"

static int	is_integer(char *av)
{
	int	i;
	int	size;

	size = ft_strlen(av);
	i = 0;
	while (i < size)
	{
		if (!ft_isdigit(av[i]) && (av[i] != '-' && av[i] != '+'))
			return (0);
		i++;
	}
	return (1);
}

int	check_input(int ac, char **av)
{
	int	i;

	i = 1;
	if (ac < 2)
	{
		ft_printf("Error\n");
		return (0);
	}
	while (i < ac - 1)
	{
		if (!is_integer(av[i]))
		{
			ft_printf("Error\n");
			return (0);
		}
		i++;
	}
	return (1);
}

int	is_dup(int number, int *avint, int ac)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (i < ac)
	{
		if (number == avint[i])
			count++;
		i++;
	}
	if (count > 1)
		return (1);
	return (0);
}

int	check_is_dup(int ac, int *avint)
{
	int	i;

	i = 0;
	while (i < ac - 1)
	{
		if (is_dup(avint[i], avint, ac))
		{
			ft_printf("Error\n");
			return (0);
		}
		i++;
	}
	return (1);
}
