/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>          +#+  +:+      
	+#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/18 17:35:24 by mtraichl          #+#    #+#             */
/*   Updated: 2026/11/19 08:15:01 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */
#include "ft_printf.h"

void	put_len(int *count, const char *s, ssize_t size, int fd)
{
	ssize_t	ret;

	if (*count < 0)
		return ;
	ret = write(fd, s, size);
	if (size < 0 || ret != size)
		*count = -1;
	else
		*count += ret;
}

int	get_format(va_list *ap, const char **s, int fd)
{
	if (**s == '\0')
		return (-1);
	if (**s == 'c')
		return (print_c(va_arg(*ap, int), fd));
	else if (**s == 'd' || **s == 'i')
		return (print_d_i(va_arg(*ap, int), fd));
	else if (**s == 's')
		return (print_s(va_arg(*ap, char *), fd));
	else if (**s == 'p')
		return (print_p(va_arg(*ap, void *), fd));
	else if (**s == 'u')
		return (print_u(va_arg(*ap, unsigned int), fd));
	else if (**s == 'x')
		return (print_hex_lower(va_arg(*ap, unsigned int), fd));
	else if (**s == 'X')
		return (print_hex_upper(va_arg(*ap, unsigned int), fd));
	else if (**s == '%')
		return (print_c('%', fd));
	return (-1);
}

static void	print_one(int *count, va_list *ap, const char **s, int fd)
{
	int	er;

	er = get_format(ap, s, fd);
	if (er < 0)
	{
		*count = -1;
		return ;
	}
	*count += er;
}

int	ft_vdprintf(int fd, const char *s, va_list *ap)
{
	int	count;

	count = 0;
	while (*s)
	{
		if (*s == '%')
		{
			s++;
			print_one(&count, ap, &s, fd);
		}
		else
			put_len(&count, s, 1, fd);
		if (count < 0)
			break ;
		s++;
	}
	return (count);
}

int	ft_dprintf(int fd, const char *s, ...)
{
	va_list	ap;
	int		count;

	if (!s)
		return (-1);
	va_start(ap, s);
	count = ft_vdprintf(fd, s, &ap);
	va_end(ap);
	return (count);
}
