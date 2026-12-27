/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_bonus.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rtouirta <rtouirta@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/22 12:25:56 by rtouirta          #+#    #+#             */
/*   Updated: 2026/12/27 05:56:59 by rtouirta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line_bonus.h"

char	*clean(char *res)
{
	free(res);
	return (NULL);
}

static char	*reading(int fd, char *res)
{
	int		read_bytes;
	char	*tmp;
	char	*buffer;

	read_bytes = 1;
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (clean(res));
	while (read_bytes > 0 && !ft_strchr(res, '\n'))
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			free(buffer);
			free(res);
			return (NULL);
		}
		buffer[read_bytes] = 0;
		tmp = ft_strjoin(res, buffer);
		free(res);
		res = tmp;
	}
	free(buffer);
	return (res);
}

char	*get_next_line(int fd)
{
	static char	*res[FD_SETSIZE];
	int			i;
	char		*line;
	char		*tmp;

	i = 0;
	if (fd < 0 || BUFFER_SIZE <= 0 || fd >= FD_SETSIZE)
		return (NULL);
	res[fd] = reading(fd, res[fd]);
	if (!res[fd] || res[fd][0] == 0)
	{
		free(res[fd]);
		res[fd] = NULL;
		return (NULL);
	}
	while (res[fd][i] != '\n' && res[fd][i])
		i++;
	line = ft_substr(res[fd], 0, i + 1);
	tmp = ft_substr(res[fd], i + 1, ft_strlen(res[fd]));
	free(res[fd]);
	res[fd] = tmp;
	return (line);
}
