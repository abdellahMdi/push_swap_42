#include "push_swap.h"


void	quick_sort_a(t_stack **head, t_chunks chunk);

size_t	partition_a(t_stacks **head, size_t first, size_t last)
{
	size_t	pivot;
	size_t	count;
	int	rot;

	rot = 0;
	pivot = (last + first) / 2;
	count = last - first + 1;
	while (count--)
	{
		if ((*head)->a->index < pivot)
			pb(head);
		else
		{
			ra(head);
			rot++;
		}
	}
	if (rot != ft_lstsize((*head)->a))
		while (rot--)
			rra(head);
	return (pivot);

}

int	partition_b(t_stacks **head, size_t first, size_t last)
{
	size_t	pivot;
	size_t	count;
	int	rot;

	rot = 0;
	pivot = (last + first) / 2;
	count = last - first + 1;

	while (count--)
	{
		if ((*head)->a->index > pivot)
			pa(head);
		else
		{
			rb(head);
			rot++;
		}
	}
	if (rot != ft_lstsize((*head)->b))
		while (rot--)
			rrb(head);
	return (pivot);
}

void	quick_sort_b(t_stack **head, t_chunks chunk)
{
	t_stack	*tmp;
	size_t	mid;

	if (chunk.min >= chunk.max)
		return ;
	if (chunk.max - chunk.min == 1)
	{
		tmp = (*head)->b->next;
		if ((*head)->b->index > tmp->index)
			sb(head);
		pa(head);
		pa(head);
		return ;
	}
	mid = 0;
	mid = partition_b(head, chunk.min, chunk.max);
	quick_sort_a(head, (t_chunk){mid + 1, chunk.max});
	quick_sort_b(head, (t_chunk){chunk.min , mid});
}

void	quick_sort_a(t_stack **head, t_chunks chunk)
{
	t_stack	*tmp;
	size_t	mid;

	if (chunk.min >= chunk.max)
		return ;
	if (chunk.max - chunk.min == 1)
	{
		tmp = (*head)->a->next;
		if ((*head)->a->index > tmp->index)
			sa(head);
		return ;
	}
	mid = 0;
	mid = partition_a(head, chunk.min, chunk.max);
	quick_sort_a(head, (t_chunk){mid + 1, chunk.max});
	quick_sort_b(head, (t_chunk){chunk.min , mid});
}

char	*complexe(t_stacks **head)
{
	set_index(head);
	quick_sort_a(head, t_chunks {0, ft_lstsize((*head)->a) - 1)};
	return ("complex");
}
