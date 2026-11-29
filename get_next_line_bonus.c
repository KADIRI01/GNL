/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkadiri <wkadiri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 13:37:14 by wkadiri           #+#    #+#             */
/*   Updated: 2026/11/26 15:20:54 by wkadiri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*ft_substr(const char *s, size_t start, size_t len)
{
	char	*sub;
	size_t	i;

	sub = malloc(len + 1);
	if (!sub)
		return (NULL);
	i = 0;
	while (i < len)
	{
		sub[i] = s[start + i];
		i++;
	}
	sub[i] = '\0';
	return (sub);
}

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

static char	*line_stash_update(char **stash)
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
		return (ft_strjoin_free(stash, NULL));
	while (!ft_strchr(stash, '\n'))
	{
		check_read = read(fd, buff, BUFFER_SIZE);
		if (check_read < 0)
		{
			free(buff);
			return (ft_strjoin_free(stash, NULL));
		}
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
	static t_fd	*head;
	t_fd		*node;
	char		*line;

	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	node = find_fd(&head, fd);
	if (!node)
		return (NULL);
	node->stash = read_to_stash(fd, node->stash);
	if (!node->stash)
	{
		delete_fd(&head, fd);
		return (NULL);
	}
	line = line_stash_update(&node->stash);
	if (!node->stash)
		delete_fd(&head, fd);
	return (line);
}
