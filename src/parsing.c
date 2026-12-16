#include "push_swap.h"

char **string_handler(int ac, char **av)
{
    char *str;
    char *temp;
    size_t i;

    i = 1;
    if (ft_strncmp(av[i], "--bench", 7))
        i++;
    if (ft_strncmp(av[i], "--simple", 8) || ft_strncmp(av[i], "--medium", 8)
        || ft_strncmp(av[i], "--complex", 9) || ft_strncmp(av[i], "--adaptive", 10))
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
        retrun (NULL);
    return (ft_split(str, ' '));
}