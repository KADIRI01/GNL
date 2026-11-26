/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkadiri <wkadiri@student.1337.ma>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 13:38:19 by wkadiri           #+#    #+#             */
/*   Updated: 2026/11/26 15:40:23 by wkadiri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

size_t	ft_strlen(const char *s)
{
	size_t	len;

	if (!s)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

char	*ft_strchr(const char *s, int c)
{
	size_t	i;

	if (!s)
		return (NULL);
	i = 0;
	while (s[i])
	{
		if (s[i] == (char)c)
			return ((char *)&s[i]);
		i++;
	}
	if ((char)c == '\0')
		return ((char *)&s[i]);
	return (NULL);
}

char	*ft_strjoin_free(char *s1, const char *s2)
{
	char	*res;
	size_t	i;
	size_t	j;

	if (s1 && !s2)
    {
        free(s1);
		return (NULL);
    }
	res = malloc(ft_strlen(s1) + ft_strlen(s2) + 1);
	if (!res)
	{
        free(s1);
		return (NULL);
    }
	i = 0;
	while (s1 && s1[i])
	{
		res[i] = s1[i];
		i++;
	}
	j = 0;
	while (s2[j])
		res[i++] = s2[j++];
	res[i] = '\0';
	free(s1);
	return (res);
}

t_fd	*find_fd(t_fd **head, int fd)
{
	t_fd	**tmp;
	t_fd	*node;

	tmp = head;
	while (*tmp)
	{
		if ((*tmp)->fd == fd)
			return (*tmp);
		tmp = &(*tmp)->next;
	}
	node = malloc(sizeof(t_fd));
	if (!node)
		return (NULL);
	node->fd = fd;
	node->stash = NULL;
	node->next = NULL;
	*tmp = node;
	return (node);
}

void	delete_fd(t_fd **head, int fd)
{
	t_fd	**tmp;
	t_fd	*node;

	tmp = head;
	while (*tmp)
	{
		if ((*tmp)->fd == fd)
		{
			node = *tmp;
			*tmp = node->next;
			free(node->stash);
			free(node);
			return ;
		}
		tmp = &(*tmp)->next;
	}
}
