/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   find_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:08:42 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:44:52 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	is_map_line(char *line)
{
	int	i;

	if (!line || !line[0])
		return (0);
	i = 0;
	while (line[i])
	{
		if (line[i] != '0' && line[i] != '1' && line[i] != 'N' && line[i] != 'S'
			&& line[i] != 'E' && line[i] != 'W' && line[i] != ' ')
			return (0);
		i++;
	}
	return (1);
}

int	find_player_position(t_game *cub3d)
{
	int	y;
	int	x;

	y = 0;
	while (y < cub3d->config.map.height)
	{
		x = 0;
		while (x < cub3d->config.map.width)
		{
			if (cub3d->config.map.grid[y][x] == 'N'
				|| cub3d->config.map.grid[y][x] == 'S'
				|| cub3d->config.map.grid[y][x] == 'E'
				|| cub3d->config.map.grid[y][x] == 'W')
			{
				cub3d->config.map.player_x = x;
				cub3d->config.map.player_y = y;
				cub3d->config.map.player_dir = cub3d->config.map.grid[y][x];
				return (1);
			}
			x++;
		}
		y++;
	}
	return (0);
}
