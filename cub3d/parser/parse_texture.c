/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_texture.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:18:12 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:03:28 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	assign_texture_path(t_game *cub3d, char *key, char *path)
{
	if (!ft_strcmp(key, "NO"))
		cub3d->config.no_texture = path;
	else if (!ft_strcmp(key, "SO"))
		cub3d->config.so_texture = path;
	else if (!ft_strcmp(key, "WE"))
		cub3d->config.we_texture = path;
	else if (!ft_strcmp(key, "EA"))
		cub3d->config.ea_texture = path;
	else
		return (0);
	return (1);
}

char	*extract_texture_path(char **parts)
{
	int		path_idx;

	path_idx = 1;
	while (parts[path_idx] && ft_strlen(parts[path_idx]) == 0)
		path_idx++;
	if (!parts[path_idx])
		return (NULL);
	return (ft_strdup(parts[path_idx]));
}

int	parse_texture(t_game *cub3d, char *line)
{
	char	**parts;
	char	*path;
	int		result;

	parts = ft_split(line, ' ');
	if (!parts || !parts[0])
		return (free_parts(parts), 0);
	path = extract_texture_path(parts);
	if (!path)
		return (free_parts(parts), 0);
	result = assign_texture_path(cub3d, parts[0], path);
	if (!result)
		return (ft_free(path), free_parts(parts), 0);
	return (free_parts(parts), 1);
}

int	is_texture_line(char *line)
{
	if (!line || !line[0])
		return (0);
	return ((line[0] == 'N' && line[1] == 'O') || (line[0] == 'S'
			&& line[1] == 'O') || (line[0] == 'W' && line[1] == 'E')
		|| (line[0] == 'E' && line[1] == 'A'));
}

void	free_parts(char **parts)
{
	int	i;

	if (!parts)
		return ;
	i = 0;
	while (parts[i])
		ft_free(parts[i++]);
	ft_free(parts);
}
