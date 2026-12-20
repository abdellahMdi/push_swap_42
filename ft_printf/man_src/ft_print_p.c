/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_p.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/31 10:07:05 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/20 22:32:43 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

void	print_x1(int *count, unsigned long n, int fd)
{
	if (n > 15)
		print_x1(count, n / 16, fd);
	put_len(count, &"0123456789abcdef"[n % 16], 1, fd);
	if (count < 0)
		return ;
}

int	print_p(void *n, int fd)
{
	int	count;

	count = 0;
	if (n == NULL)
	{
		put_len(&count, "(nil)", 5, fd);
		return (count);
	}
	put_len(&count, "0x", 2, fd);
	print_x1(&count, (unsigned long)n, fd);
	return (count);
}
