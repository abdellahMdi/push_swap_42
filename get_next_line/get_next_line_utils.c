/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdemahm <abdemahm@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 02:20:20 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/20 00:09:55 by abdemahm         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ftm_strjoin(char const *s1, char const *s2)
{
	size_t	index1;
	size_t	index2;
	size_t	i;
	char	*p;

	if (!s1 || !s2)
		return (NULL);
	i = -1;
	index1 = ftm_strlen(s1, 0);
	index2 = ftm_strlen(s2, 0);
	p = (char *)malloc(sizeof(char) * (index1 + index2 + 1));
	if (!p)
		return (NULL);
	while (++i < index1)
		p[i] = s1[i];
	i = -1;
	while (++i < index2)
		p[i + index1] = s2[i];
	p[index1 + index2] = '\0';
	return (p);
}

char	*ftm_strchr(const char *s, int c)
{
	int	i;

	i = 0;
	if (!s)
		return (NULL);
	while (s[i])
	{
		if (s[i] == (unsigned char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((unsigned char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

size_t	ftm_strlen(const char *s, char c)
{
	size_t	i;

	i = 0;
	if (!s)
		return (0);
	while (s[i] && s[i] != c)
		i++;
	return (i);
}

char	*ftm_strdup(const char *s)
{
	size_t	len;
	char	*str;

	len = ftm_strlen(s, 0);
	if (!s)
		return (NULL);
	str = ftm_substr(s, 0, len);
	if (!str)
		return (NULL);
	return (str);
}

char	*ftm_substr(char const *s, unsigned int start, size_t len)
{
	char	*p;
	size_t	i;

	if (!s)
		return (NULL);
	if (start >= ftm_strlen(s, 0))
		len = 0;
	else if (len >= ftm_strlen(s, 0) - start)
		len = ftm_strlen(s, 0) - start;
	p = (char *)malloc(sizeof(char) * (len + 1));
	if (!p)
		return (NULL);
	i = 0;
	while (i < len && s[start + i])
	{
		p[i] = s[start + i];
		i++;
	}
	p[i] = '\0';
	return (p);
}
