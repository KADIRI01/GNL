/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkadiri <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 11:50:02 by wkadiri           #+#    #+#             */
/*   Updated: 2026/11/24 04:40:00 by wkadiri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char *stash)
{
	char	*line;
	size_t	index;
	size_t	len;

	if (!stash || stash[0] == '\0')
		return (NULL);
	len = 0;
	while (stash[len] && stash[len] != '\n')
		len++;
	if (stash[len] == '\n')
		len++;
	line = malloc(len + 1);
	if (!line)
		return (NULL);
	index = 0;
	while (index < len)
	{
		line[index] = stash[index];
		index++;
	}
	line[index] = '\0';
	return (line);
}

static char	*advance_stash(char *stash)
{
	size_t	index;
	size_t	j;
	char	*tmp;

	index = 0;
	while (stash[index] && stash[index] != '\n')
		index++;
	if (!stash[index] || !stash[index + 1])
		return (free_null(stash, NULL));
	index++;
	tmp = malloc(ft_strlen(stash + index) + 1);
	if (!tmp)
		return (free_null(stash, NULL));
	j = 0;
	while (stash[index])
		tmp[j++] = stash[index++];
	tmp[j] = '\0';
	free(stash);
	return (tmp);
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
	line = extract_line(stash);
	if (!line)
	{
		stash = free_null(stash, NULL);
		return (NULL);
	}
	stash = advance_stash(stash);
	return (line);
}
