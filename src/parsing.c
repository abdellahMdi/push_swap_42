#include "push_swap.h"

char **string_handler(int ac, char **av)
{
    char *str;
    char *temp;
    size_t i;
		char *set;

    i = 1;
    if (!ft_memcmp(av[i], "--bench", 7))
        i++;
    if (!ft_memcmp(av[i], "--simple", 8) || !ft_memcmp(av[i], "--medium", 8)
        || !ft_memcmp(av[i], "--complex", 9) || !ft_memcmp(av[i], "--adaptive", 10))
        i++;
    str = ft_strdup(av[i++]);
    while (i < ac && str)
    {
        temp = str;
        str = ft_strjoin(str, " ");
        free(temp);
        temp = str;
        str = ft_strjoin(str, av[i++]);
        free(temp);
    }
    if (!str)
        return (NULL);
		set = " \n\t\a\b\v\f\r";
    return (ft_split(str, set));
}
