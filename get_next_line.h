/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: wkadiri <marvin@42.fr>                     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/19 11:50:37 by wkadiri           #+#    #+#             */
/*   Updated: 2026/11/19 11:50:40 by wkadiri          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BUFFER_SIZE
# define    BUFFER_SIZE = 42
#endif

#ifndef GET_NEXT_LINE.H
# define    GET_NEXT_LINE.H

#include <unistd.h>
#include <stdlib.h>
char    *get_next_line(int fd);

#endif


