/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkadiri <wkadiri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 13:37:14 by wkadiri           #+#    #+#             */
/*   Updated: 2026/11/26 15:00:30 by wkadiri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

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
    {
        free(stash);
		return (NULL);
    }
	index++;
	tmp = malloc(ft_strlen(stash + index) + 1);
	if (!tmp)
	{
        free(stash);
		return (NULL);
    }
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
	{
        free(stash);
		return (NULL);
    }
	while (!ft_strchr(stash, '\n'))
	{
		check_read = read(fd, buff, BUFFER_SIZE);
		if (check_read < 0)
		{
            free(stash);
            free(buff);
		    return (NULL);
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
    t_fd    *node;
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
	line = extract_line(node->stash);
	if (!line)
	{
		delete_fd(&head, fd)
		return (NULL);
	}
	node->stash = advance_stash(node->stash);
    if (!node->stash)
		remove_fd(&head, fd);
	return (line);
}

