#include <stdio.h>
#include "get_next_line/get_next_line.h"   /* wherever t_operations is declared */

int main(int ac, char **av)
{
	t_operations	*l = read_op();
	t_operations	*t = l;
	t_operations	*tmp;

	(void)av;
	while (ac > 1 && t && t->next)
		t = t->next;
	while (t)
	{
		putchar(t->c1);
		putchar(t->c2);
		if (t->c3 != '0')      /* change if you switch the sentinel */
			putchar(t->c3);
		putchar('\n');
		t = (ac > 1) ? t->prev : t->next;
	}
	while (l)
	{
		tmp = l->next;
		free(l);
		l = tmp;
	}
	return (0);
}