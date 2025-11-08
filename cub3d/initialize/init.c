/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:10:06 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:33:42 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

static void	init_direction_west(t_game *game)
{
	game->player.dir_x = -1;
	game->player.dir_y = 0;
	game->player.plane_x = 0;
	game->player.plane_y = -tan((FOV * PI / 180.0) / 2);
	game->player.angle = PI;
}

void	init_player_direction(t_game *game)
{
	if (game->config.map.player_dir == 'N')
		init_direction_north(game);
	else if (game->config.map.player_dir == 'S')
		init_direction_south(game);
	else if (game->config.map.player_dir == 'E')
		init_direction_east(game);
	else if (game->config.map.player_dir == 'W')
		init_direction_west(game);
}
