/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mtraichl <mtraichl@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 01:48:55 by abdemahm          #+#    #+#             */
/*   Updated: 2026/12/22 09:45:45 by mtraichl         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*ft_read_write(char *stash, char *buffer)
{
	char	*temp;

	if (!stash)
		stash = ftm_strdup(buffer);
	else
	{
		temp = ftm_strjoin(stash, buffer);
		free(stash);
		if (!temp)
			return (NULL);
		stash = temp;
	}
	return (stash);
}

char	*fill_line(char **stash, long n)
{
	char	*lign;
	char	*temp;

	lign = NULL;
	temp = *stash;
	if (n == 0 && !ftm_strchr(*stash, '\n'))
	{
		if (*stash && **stash != '\0')
			lign = ftm_strdup(*stash);
		free(*stash);
		*stash = NULL;
		return (lign);
	}
	lign = ftm_substr(*stash, 0, ftm_strlen(*stash, '\n') + 1);
	*stash = ftm_substr(*stash, ftm_strlen(*stash, '\n') + 1, ftm_strlen(*stash,
				0));
	free(temp);
	if (*stash)
		return (lign);
	free(*stash);
	return (NULL);
}

char	*free_vars(char **stash, char **buffer)
{
	free(*stash);
	*stash = NULL;
	if (*buffer)
		free(*buffer);
	return (NULL);
}

char	*exit_r(char *stash)
{
	free(stash);
	stash = NULL;
	return (NULL);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*buffer;
	long		byread;

	if (fd == -2)
		return (exit_r(stash));
	byread = 1;
	buffer = NULL;
	if (fd < 0 || BUFFER_SIZE <= 0)
		byread = -1;
	while (byread >= 0)
	{
		if (ftm_strchr(stash, '\n') || byread == 0)
			return (fill_line(&stash, byread));
		buffer = (char *)malloc(sizeof(char) * ((size_t)BUFFER_SIZE + 1));
		if (!buffer)
			break ;
		byread = read(fd, buffer, BUFFER_SIZE);
		if (byread < 0)
			break ;
		buffer[byread] = '\0';
		stash = ft_read_write(stash, buffer);
		free(buffer);
	}
	return (free_vars(&stash, &buffer));
}
