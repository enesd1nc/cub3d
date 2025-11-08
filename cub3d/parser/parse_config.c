/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_config.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:29:59 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 13:35:32 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <fcntl.h>
#include <unistd.h>

static int	is_color_line(char *line)
{
	if (!line || !line[0])
		return (0);
	return (line[0] == 'F' || line[0] == 'C');
}

static int	is_empty_or_whitespace(char *line)
{
	int	i;

	if (!line || !line[0])
		return (1);
	i = 0;
	while (line[i])
	{
		if (line[i] != ' ' && line[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

static int	handle_config_line(t_game *game, char **lines, int i,
		int *map_start)
{
	if (is_texture_line(lines[i]))
	{
		if (!parse_texture(game, lines[i]))
			return (error_exit(game, "Failed to parse texture"), 0);
	}
	else if (is_color_line(lines[i]))
	{
		if (!parse_color(game, lines[i]))
			return (error_exit(game, "Failed to parse color"), 0);
	}
	else if (is_map_line(lines[i]))
	{
		if (*map_start == -1)
			*map_start = i;
	}
	else if (!is_empty_or_whitespace(lines[i]))
	{
		return (error_exit(game, "Invalid line in config"), 0);
	}
	return (1);
}

static int	parse_config_content(t_game *game, char *content)
{
	char	**lines;
	int		i;
	int		map_start;

	if (!check_map_newline(content))
		return (ft_free(content), error_exit(game, "Map contains empty line"),
			0);
	lines = ft_split(content, '\n');
	if (!lines)
		return (ft_free(content), error_exit(game, "Memory allocation failed"),
			0);
	ft_free(content);
	i = -1;
	map_start = -1;
	while (lines[++i])
	{
		if (!handle_config_line(game, lines, i, &map_start))
			return (free_lines(lines), 0);
	}
	if (map_start == -1)
		return (free_lines(lines), error_exit(game, "No map found"), 0);
	if (!parse_map(game, lines, map_start))
		return (free_lines(lines), error_exit(game, "Failed to parse map"), 0);
	free_lines(lines);
	return (1);
}

int	parse_config_file(t_game *game, char *filename)
{
	int		fd;
	char	*content;

	if (!filename || ft_strlen(filename) < 5 || ft_strcmp(filename
			+ ft_strlen(filename) - 4, ".cub"))
		return (error_exit(game, "Invalid file extension"), 0);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (error_exit(game, "Cannot open file"), 0);
	content = get_next_line(fd);
	close(fd);
	if (!content)
		return (error_exit(game, "Failed to read file"), 0);
	return (parse_config_content(game, content));
}
