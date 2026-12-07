#include <stdio.h>
#include <stdlib.h>

float	get_disorder(int ac, int *av)
{
	int	i;
	int	j;
	size_t	mistakes;
	float	res;


	i = 0;
	mistakes = 0;
	while (i < ac)
	{
		j = i + 1;
		while (j < ac - 1)
		{
			if (av[i] > av[j])
				mistakes++;
			j++;
		}
		i++;
	}
	ac--;
	res = (double)mistakes / ((ac * (ac - 1)) / 2);
	return (res);
}


int	*convert_to_int(int ac, char **av)
{
	int	i;
	int	*avint;

	avint = malloc(sizeof(int) * ac);
	if (!avint)
		return (NULL);
	i = 0;
	while (i < ac - 1)
	{
		avint[i] = atoi(av[i + 1]);
		i++;
	}
	return (avint);
}

int	main(int ac, char **av)
{
	double	disorder;
	int	*avint;

	avint = convert_to_int(ac, av);
	disorder = get_disorder(ac, avint);
	printf("%.2f\n", disorder);
	if (disorder < 0.2)
		simple();
	else if (disorder < 0.5)
		medium();
	else
		complexe();
}
