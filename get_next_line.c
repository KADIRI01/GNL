/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkadiri <wkadiri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/24 17:43:39 by wkadiri           #+#    #+#             */
/*   Updated: 2026/11/26 13:36:34 by wkadiri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"
static size_t	line_length(const char *stash)
{
	size_t	len;

	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	return (len);
}

static char	*split_stash(char **stash)
{
	char	*line;
	char	*rest;
	size_t	len;
	size_t	total;

	len = line_length(*stash);
	total = ft_strlen(*stash);
	line = NULL;
	rest = NULL;
	if (len > 0)
		line = ft_substr(*stash, 0, len);
	if (line && total > len)
	{
		rest = ft_substr(*stash, len, total - len);
		if (!rest)
		{
			free(line);
			line = NULL;
		}
	}
	free(*stash);
	*stash = rest;
	return (line);
}

static char	*read_to_stash(int fd, char *stash)
{
	char	*buff;
	ssize_t	check_read;

	buff = malloc(BUFFER_SIZE + 1);
	if (!buff)
		return (free_null(stash, NULL));
	while (!ft_strchr(stash, '\n'))
	{
		check_read = read(fd, buff, BUFFER_SIZE);
		if (check_read < 0)
			return (free_null(stash, buff));
		if (check_read == 0)
			break ;
		buff[check_read] = '\0';
		stash = ft_strjoin_free(stash, buff);
		if (!stash)
			break ;
	}
	free(buff);
	return (stash);
}

char	*get_next_line(int fd)
{
	static char	*stash;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	stash = read_to_stash(fd, stash);
	if (!stash)
		return (NULL);
	return (split_stash(&stash));
}
