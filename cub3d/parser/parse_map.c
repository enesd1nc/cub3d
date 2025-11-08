/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:39:01 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:44:08 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	get_map_dimensions(char **lines, int start, int *height, int *width)
{
	int	i;

	*height = 0;
	*width = 0;
	i = start;
	while (lines[i] && is_map_line(lines[i]))
	{
		(*height)++;
		if ((int)ft_strlen(lines[i]) > *width)
			*width = (int)ft_strlen(lines[i]);
		i++;
	}
	return (1);
}

static int	allocate_map_grid(t_game *cub3d, int height, int width)
{
	int	i;

	cub3d->config.map.grid = ft_malloc(height * sizeof(char *));
	if (!cub3d->config.map.grid)
		return (0);
	i = 0;
	while (i < height)
	{
		cub3d->config.map.grid[i] = ft_malloc(width + 1);
		if (!cub3d->config.map.grid[i])
			return (free_map_grid(cub3d, i), 0);
		ft_memset(cub3d->config.map.grid[i], '\0', width + 1);
		i++;
	}
	return (1);
}

static void	fill_map_line(char *dst, char *src, int max_width)
{
	int	len;

	ft_strncpy(dst, src, (int)ft_strlen(src));
	while ((int)ft_strlen(dst) < max_width)
	{
		len = ft_strlen(dst);
		dst[len] = ' ';
		dst[len + 1] = '\0';
	}
}

static int	fill_map_grid(t_game *cub3d, char **lines, int start)
{
	int	i;

	i = 0;
	while (i < cub3d->config.map.height)
	{
		fill_map_line(cub3d->config.map.grid[i],
			lines[start + i], cub3d->config.map.width);
		i++;
	}
	return (1);
}

int	parse_map(t_game *cub3d, char **lines, int start)
{
	if (!get_map_dimensions(lines, start,
			&cub3d->config.map.height, &cub3d->config.map.width))
		return (0);
	if (!allocate_map_grid(cub3d, cub3d->config.map.height,
			cub3d->config.map.width))
		return (0);
	if (!fill_map_grid(cub3d, lines, start))
		return (0);
	return (find_player_position(cub3d) && validate_map(cub3d));
}
