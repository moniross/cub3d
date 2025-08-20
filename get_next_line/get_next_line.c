/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 17:10:36 by mofouzi           #+#    #+#             */
/*   Updated: 2025/02/22 16:26:07 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

static char	*extract_line(char **rest, char *newline_pos)
{
	char	*line;
	char	*temp;

	if (!rest || !*rest)
		return (NULL);
	line = ft_substr(*rest, 0, newline_pos - *rest);
	if (!line)
		return (NULL);
	temp = ft_strdup(newline_pos + 1);
	if (!temp)
	{
		free(line);
		return (NULL);
	}
	free(*rest);
	*rest = NULL;
	*rest = temp;
	return (line);
}

static char	*ft_cleanup(char **rest, char **buffer, ssize_t bytes)
{
	char	*line;

	free(*buffer);
	*buffer = NULL;
	if (bytes == -1)
	{
		if (*rest)
		{
			free(*rest);
			*rest = NULL;
		}
		return (NULL);
	}
	if (*rest && **rest)
	{
		line = ft_strdup(*rest);
		free(*rest);
		*rest = NULL;
		if (!line)
			return (NULL);
		return (line);
	}
	free(*rest);
	*rest = NULL;
	return (NULL);
}

static char	*ft_read(int fd, char **rest, char *buffer)
{
	char	*temp;
	ssize_t	bytes;
	char	*newline_pos;

	bytes = read(fd, buffer, BUFFER_SIZE);
	while (bytes > 0)
	{
		buffer[bytes] = '\0';
		temp = ft_strjoin(*rest, buffer);
		free(*rest);
		if (!temp)
		{
			free(buffer);
			return (NULL);
		}
		*rest = temp;
		newline_pos = ft_strchr(*rest, '\n');
		if (newline_pos)
		{
			free(buffer);
			return (extract_line(rest, newline_pos));
		}
		bytes = read(fd, buffer, BUFFER_SIZE);
	}
	return (ft_cleanup(rest, &buffer, bytes));
}

int	ft_rest(char *str, int fd)
{
	if (fd == -10)
	{
		free(str);
		return (1);
	}
	return (0);
}

char	*get_next_line(int fd)
{
	static char	*rest;
	char		*line;
	char		*buffer;

	if (ft_rest(rest, fd) == 1 || fd < 0 || fd >= OPEN_MAX
		|| BUFFER_SIZE <= 0 || BUFFER_SIZE > INT_MAX)
		return (NULL);
	buffer = malloc((size_t)BUFFER_SIZE + 1);
	if (!buffer)
		return (NULL);
	if (!rest)
		rest = ft_strdup("");
	if (!rest)
	{
		free(buffer);
		return (NULL);
	}
	if (ft_strchr(rest, '\n'))
	{
		line = extract_line(&rest, ft_strchr(rest, '\n'));
		free(buffer);
		return (line);
	}
	line = ft_read(fd, &rest, buffer);
	return (line);
}
