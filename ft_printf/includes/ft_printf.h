/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 14:46:10 by mtraichl          #+#    #+#             */
/*   Updated: 2026/12/22 05:27:34 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include "../libft/libft.h"
# include <stdarg.h>

int		ft_dprintf(int fd, const char *s, ...);
int		ft_printf(const char *s, ...);
void	put_len(int *count, const char *s, ssize_t size, int fd);

int		print_c(char c, int fd);
int		print_hex_lower(unsigned int n, int fd);
int		print_hex_upper(unsigned int n, int fd);
int		print_d_i(int n, int fd);
int		print_p(void *n, int fd);
int		print_u(unsigned int n, int fd);
int		print_s(const char *s, int fd);
int		ft_vdprintf(int fd, const char *s, va_list *ap);

#endif
