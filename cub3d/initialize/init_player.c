/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_player.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:04:55 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:35:07 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static void	init_player_keys(t_game *game)
{
	game->player.key_up = false;
	game->player.key_down = false;
	game->player.key_left = false;
	game->player.key_right = false;
	game->player.left_rotate = false;
	game->player.right_rotate = false;
}

void	init_direction_north(t_game *game)
{
	game->player.dir_x = 0;
	game->player.dir_y = -1;
	game->player.plane_x = tan((FOV * PI / 180.0) / 2);
	game->player.plane_y = 0;
	game->player.angle = 3 * PI / 2;
}

void	init_direction_south(t_game *game)
{
	game->player.dir_x = 0;
	game->player.dir_y = 1;
	game->player.plane_x = -tan((FOV * PI / 180.0) / 2);
	game->player.plane_y = 0;
	game->player.angle = PI / 2;
}

void	init_direction_east(t_game *game)
{
	game->player.dir_x = 1;
	game->player.dir_y = 0;
	game->player.plane_x = 0;
	game->player.plane_y = tan((FOV * PI / 180.0) / 2);
	game->player.angle = 0;
}

int	init_player(t_game *game)
{
	game->player.x = game->config.map.player_x * TILE_SIZE + TILE_SIZE / 2;
	game->player.y = game->config.map.player_y * TILE_SIZE + TILE_SIZE / 2;
	init_player_keys(game);
	init_player_direction(game);
	return (1);
}
