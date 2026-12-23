/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 02:09:57 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/22 07:40:30 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_NEXT_LINE_H
# define GET_NEXT_LINE_H

# include <stdlib.h>
# include <unistd.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 1
# endif

char	*get_next_line(int fd);
char	*ft_read_write(char *stash, char *buffer);
char	*fill_line(char **stash, long n);
char	*ftm_strjoin(char const *s1, char const *s2);
char	*ftm_strchr(const char *s, int c);
size_t	ftm_strlen(const char *s, char c);
char	*ftm_strdup(const char *s);
char	*ftm_substr(char const *s, unsigned int start, size_t len);

#endif
