#include "push_swap.h"

int	main(int ac, char **av)
{
	double	disorder;
	int	*avint;

	avint = convert_to_int(ac, av);
	if (!check_is_dup(ac, avint) || !check_input(ac, av))
		return (0);
	disorder = get_disorder(ac, avint);
	printf("%.2f\n", disorder);
	/*if (disorder < 0.2)
		simple();
	else if (disorder < 0.5)
		medium();
	else
		complexe();
		*/
	return (0);
}
