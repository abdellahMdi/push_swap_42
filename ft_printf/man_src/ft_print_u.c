/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_print_u.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>          +#+  +:+
	+#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 18:53:24 by mtraichl          #+#    #+#             */
/*   Updated: 2026/11/18 17:41:08 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static void	put_nbr_len(int *count, unsigned int n, int fd)
{
	char	c;

	if (n >= 10)
		put_nbr_len(count, n / 10, fd);
	c = n % 10 + '0';
	put_len(count, &c, 1, fd);
}

int	print_u(unsigned int n, int fd)
{
	int	count;

	count = 0;
	put_nbr_len(&count, n, fd);
	return (count);
}
