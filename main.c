#include "push_swap.h"

t_stacks	*allocate_and_fill_list(t_stacks *head, long	*avint, int ac)
{
	int	i;

	head = malloc(sizeof(t_stacks));
	if (!head)
		return (NULL);
	head->operations = malloc(50);
	ft_memset(head->operations, '$', 50);
	i = -1;
	while (++i < ac - 1)
		ft_lstadd_back(&(head)->a, ft_lstnew(&avint[i]));
	return (head);
}

void	print_list(t_stacks *tmp)
{
	t_stack	*a;

	a = tmp->a;
	while (a)
	{
		printf("%ld\n", a->num);
		a = a->next;
	}
}


// void    selection_sort(t_stacks **head, int size)
// {
//     int i;
//     int j;
//     int min;

//     i = 0;
//     while (i < size - 1)
//     {
//         min = i;
//         j = i + 1;
//         while (j < size)
//         {
//             if ((*head)->a->num < (*head)->a->next)
//                 min = j;
//             j++;
//         }
//         if (min != i)
//             swap(&arr[i], &arr[min]);
//         i++;
//     }
// }

// void	selection_sort(t_stacks **head)
// {

// }

int	main(int ac, char **av)
{
	double	disorder;
	long	*avint;
	t_stacks	*head;

	head = NULL;
	if (!check_input(ac, av))
		exit(1);
	avint = convert_to_int(ac, av);
	if (!check_is_int(ac, avint) || !check_is_dup(ac, avint))
	{
		free(avint);
		exit(1);
	}

	disorder = get_disorder(ac, avint);
	head = allocate_and_fill_list(head, avint, ac);
	print_list(head);
	printf("---------------------------\n");
	(&head);
	print_list(head);
	//printf("%.2f\n", disorder);
	/*if (disorder < 0.2)
		simple();
	else if (disorder < 0.5)
		medium();
	else
		complexe();
		*/
	free(avint);
	exit(1);
}
