/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkadiri <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 11:50:02 by wkadiri           #+#    #+#             */
/*   Updated: 2026/11/19 11:50:06 by wkadiri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char    *extract_line(char  **stash, char *line)
{
    ssize_t index;
    size_t  len;

    index = 0;
    len = 0;
    if (stash[0] == '\0')
        return (NULL);
    while (stash[len] || stash[len] != '\n')
        len++;
    line = malloc(len + 1);
    if (!line)
        return (NULL);
    while (stash[index] != '\n')
    {
        line[i] = stash[i];
        i++;
    }
    if (stash[i] == '\n')
        line[i] = '\n';
    line[i] = '\0'
    return (line);
}

char    *advance_stash(char **stash)
{
    ssize_t index;
    ssize_t new_start;
    char    *tmp;

    index = 0;
    while (*stash[index] != '\n')
        index++;
    index++;
    new_start = index;
    while (*stash[index])
        i++;
    if (index - new_start == 0)
        return (NULL);
    tmp = malloc(index - new_start);
    if (!tmp)
        return (NULL);
    while (*stash[new_start])
    {
        tmp[new_start] = *stash[new_start];
        new_start++;
    }
    free(*stash);
    *stash = tmp;
    free(tmp);
    return (*stash)
}

char    *get_next_line(int fd)
{
    static char *stash;
    ssize_t check_read;
    char    *tmp;
    char    *buff;
    char    *line;

    if (fd < 0 || BUFFER_SIZE <= 0)
        return (NULL);
    buff = malloc(BUFFER_SIZE + 1);
    while (!strchr(stash, '\n'))
    {
        check_read = read(fd, buff, BUFFER_SIZE);
        if (check_read < 0)
        {
            free(stash);
            stash = NULL;
            free(buff);
            return (NULL);
        }
        if (check_read == 0)
        {
            free(buff)
            break;
        }
        buff[check_read] = '\0';
        tmp = strjoin(stash, buff);
        if (!tmp)
            return (NULL);
        free(stash);
        stash = tmp;
        if (!stash)
            return (NULL);
    }
    free(buff);
    if (!stash)
        return NULL;
    line = extract_line(&stash, line);
    stash = advance_stash(&stash);
    if (!line)
        return (NULL);
    return (line);
}
