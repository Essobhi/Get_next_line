/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: oessobhi <oessobhi@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 16:28:54 by oessobhi          #+#    #+#             */
/*   Updated: 2025/12/09 18:13:01 by oessobhi         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

static char	*gnl_cleanup(char **stash, char **buf)
{
	if (stash && *stash)
	{
		free(*stash);
		*stash = NULL;
	}
	if (buf && *buf)
	{
		free(*buf);
		*buf = NULL;
	}
	return (NULL);
}

static int	gnl_read_fd(int fd, char **stash, char *buf)
{
	ssize_t	r;
	char	*tmp;

	if (!stash || !buf)
		return (-1);
	if (!*stash)
		*stash = ft_strdup("");
	if (!*stash)
		return (-1);
	r = 1;
	while (!ft_strchr(*stash, '\n') && r > 0)
	{
		r = read(fd, buf, BUFFER_SIZE); 
		if (r < 0)
			return (-1);
		buf[r] = '\0';
		tmp = *stash;
		*stash = ft_strjoin(tmp, buf);
		free(tmp);
		if (!*stash)
			return (-1);
	}
	return (1);
}

static char	*gnl_extract(char *stash)
{
	int		i;
	char	*line;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\n')
		i++;
	line = malloc(i + 1);
	if (!line)
		return (NULL);
	i = 0;
	while (stash[i] && stash[i] != '\n')
	{
		line[i] = stash[i];
		i++;
	}
	if (stash[i] == '\n')
	{
		line[i] = '\n';
		i++;
	}
	line[i] = '\0';
	return (line);
}

static char	*gnl_remainder(char *stash)
{
	int		i;
	char	*rest;

	i = 0;
	while (stash[i] && stash[i] != '\n')
		i++;
	if (stash[i] == '\0')
		return (NULL);
	rest = ft_strdup(stash + i + 1);
	if (!rest || !*rest)
	{
		free(rest);
		return (NULL);
	}
	return (rest);
}

char	*get_next_line(int fd)
{
	static char	*stash[OPEN_MAX];
	char		*buf;
	char		*line;
	char		*rest;
	int			status;

	if (fd < 0 || fd >= OPEN_MAX || BUFFER_SIZE <= 0
		|| BUFFER_SIZE >= 2147483647)
		return (NULL);
	buf = malloc(BUFFER_SIZE + 1);
	if (!buf)
		return (gnl_cleanup(&stash[fd], NULL));
	if (read(fd, buf, 0) == -1)
		return (gnl_cleanup(&stash[fd], &buf));
	status = gnl_read_fd(fd, &stash[fd], buf);
	free(buf);
	if (status < 0)
		return (gnl_cleanup(&stash[fd], NULL));
	if (!stash[fd] || !*stash[fd])
		return (gnl_cleanup(&stash[fd], NULL));
	line = gnl_extract(stash[fd]);
	if (!line)
		return (gnl_cleanup(&stash[fd], NULL));
	rest = gnl_remainder(stash[fd]);
	return (free(stash[fd]), stash[fd] = rest, line);
}
