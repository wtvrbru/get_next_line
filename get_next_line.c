/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: rtouirta <rtouirta@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/08 18:00:28 by rtouirta          #+#    #+#             */
/*   Updated: 2026/12/12 16:09:55 by rtouirta         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

char	*get_next_line(int fd)
{
	char *buffer;
	static char *res;
	int read_bytes;
	int i;
	char *tmp;
	char *line;

	read_bytes = 1;
	i = 0;
	if (fd < 0 || BUFFER_SIZE <= 0)
		return (NULL);
	buffer = malloc(BUFFER_SIZE + 1);
	if (buffer == NULL)
		return (NULL);
	while (read_bytes > 0)
	{
		read_bytes = read(fd, buffer, BUFFER_SIZE);
		if (read_bytes == -1)
		{
			free(buffer);
			return (NULL);
		}
		buffer[read_bytes] = 0;
		tmp = ft_strjoin(res, buffer);

		free(res);
		res = tmp;
		if (ft_strchr(res, '\n'))
			break ;
	}
	if (res[0] == 0)
	{
		free(res);
		res = NULL;
		free(buffer);
		return (NULL);
	}
	while (res[i] != '\n' && res[i])
	{
		i++;
	}
	line = ft_substr(res, 0, i + 1);
	tmp = ft_substr(res, i + 1, ft_strlen(res));
	free(res);
	res = tmp;
	free(buffer);
	return (line);
}