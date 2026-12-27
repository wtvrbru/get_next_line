/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rtouirta <rtouirta@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:00:28 by rtouirta          #+#    #+#             */
/*   Updated: 2026/12/27 05:55:39 by rtouirta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*clean(char *res)
{
	free(res);
	return (NULL);
}

char	*reading(int fd, char *res)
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
	static char	*res;
	int			i;
	char		*line;
	char		*tmp;

	i = 0;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	res = reading(fd, res);
	if (!res || res[0] == 0)
	{
		free(res);
		res = NULL;
		return (NULL);
	}
	while (res[i] != '\n' && res[i])
		i++;
	line = ft_substr(res, 0, i + 1);
	tmp = ft_substr(res, i + 1, ft_strlen(res));
	free(res);
	res = tmp;
	return (line);
}
