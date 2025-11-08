/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   is_valid_position.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:17:21 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:18:43 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	is_wall_cell(char c)
{
	return (c == '1');
}

static int	is_valid_map_coords(t_game *game, int map_x, int map_y)
{
	return (map_y >= 0 && map_y < game->config.map.height && map_x >= 0
		&& map_x < game->config.map.width);
}

int	is_valid_position_two(t_game *game, double x, double y, double margin)
{
	int	map_x;
	int	map_y;

	map_x = (int)((x + margin) / TILE_SIZE);
	map_y = (int)((y - margin) / TILE_SIZE);
	if (is_valid_map_coords(game, map_x, map_y)
		&& is_wall_cell(game->config.map.grid[map_y][map_x]))
	{
		return (0);
	}
	map_x = (int)((x + margin) / TILE_SIZE);
	map_y = (int)((y + margin) / TILE_SIZE);
	if (is_valid_map_coords(game, map_x, map_y)
		&& is_wall_cell(game->config.map.grid[map_y][map_x]))
	{
		return (0);
	}
	return (1);
}

int	is_valid_position(t_game *game, double x, double y)
{
	double	margin;
	int		map_x;
	int		map_y;

	margin = 5.0;
	map_x = (int)((x - margin) / TILE_SIZE);
	map_y = (int)((y - margin) / TILE_SIZE);
	if (is_valid_map_coords(game, map_x, map_y)
		&& is_wall_cell(game->config.map.grid[map_y][map_x]))
	{
		return (0);
	}
	map_x = (int)((x - margin) / TILE_SIZE);
	map_y = (int)((y + margin) / TILE_SIZE);
	if (is_valid_map_coords(game, map_x, map_y)
		&& is_wall_cell(game->config.map.grid[map_y][map_x]))
	{
		return (0);
	}
	return (is_valid_position_two(game, x, y, margin));
}
