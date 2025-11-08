/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:13:14 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 13:16:20 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <unistd.h>

static char	*append_char_to_line(char *line, int line_size, char c)
{
	char	*new_line;

	new_line = ft_malloc(line_size + 2);
	if (!new_line)
	{
		if (line)
			ft_free(line);
		return (NULL);
	}
	if (line)
	{
		ft_strncpy(new_line, line, line_size);
		ft_free(line);
	}
	else
		new_line[0] = '\0';
	new_line[line_size] = c;
	new_line[line_size + 1] = '\0';
	return (new_line);
}

static char	*read_file_content(int fd)
{
	char	*line;
	int		line_size;
	char	buffer[1];
	ssize_t	bytes_read;

	line = NULL;
	line_size = 0;
	bytes_read = read(fd, buffer, 1);
	while (bytes_read > 0)
	{
		if (buffer[0] == '\n')
			break ;
		line = append_char_to_line(line, line_size, buffer[0]);
		if (!line)
			return (NULL);
		line_size++;
		bytes_read = read(fd, buffer, 1);
	}
	if (bytes_read == 0 && line_size == 0)
		return (NULL);
	if (line_size == 0)
		return (ft_strdup(""));
	return (line);
}

static char	*append_line_to_content(char *content, int content_size, char *line)
{
	char	*new_content;
	int		line_len;
	int		i;

	line_len = ft_strlen(line);
	new_content = ft_malloc(content_size + line_len + 2);
	if (!new_content)
	{
		if (content)
			ft_free(content);
		return (NULL);
	}
	i = -1;
	while (++i < content_size)
		new_content[i] = content[i];
	i = -1;
	while (++i < line_len)
		new_content[content_size + i] = line[i];
	new_content[content_size + line_len] = '\n';
	new_content[content_size + line_len + 1] = '\0';
	if (content)
		ft_free(content);
	return (new_content);
}

char	*get_next_line(int fd)
{
	char	*content;
	char	*line;
	int		content_size;

	content = NULL;
	content_size = 0;
	line = read_file_content(fd);
	while (line != NULL)
	{
		content = append_line_to_content(content, content_size, line);
		if (!content)
			return (NULL);
		content_size += ft_strlen(line) + 1;
		ft_free(line);
		line = read_file_content(fd);
	}
	return (content);
}
