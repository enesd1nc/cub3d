/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_dda.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:17:47 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:21:26 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	set_ray_direction(t_ray *ray, t_player *player, int x)
{
	ray->camera_x = (2 * x / (double)WINDOW_WIDTH) - 1;
	ray->ray_dir_x = player->dir_x + (player->plane_x * ray->camera_x);
	ray->ray_dir_y = player->dir_y + (player->plane_y * ray->camera_x);
	ray->map_x = (int)(player->x / TILE_SIZE);
	ray->map_y = (int)(player->y / TILE_SIZE);
	ray->hit = 0;
}

static void	init_deltas(t_ray *ray, t_player *player, double *pos_x,
		double *pos_y)
{
	*pos_x = player->x / TILE_SIZE;
	*pos_y = player->y / TILE_SIZE;
	if (ray->ray_dir_x == 0)
		ray->delta_dist_x = 1e30;
	else
		ray->delta_dist_x = fabs(1 / ray->ray_dir_x);
	if (ray->ray_dir_y == 0)
		ray->delta_dist_y = 1e30;
	else
		ray->delta_dist_y = fabs(1 / ray->ray_dir_y);
}

void	init_steps_and_deltas(t_ray *ray, t_player *player, int x)
{
	double	pos_x;
	double	pos_y;

	set_ray_direction(ray, player, x);
	init_deltas(ray, player, &pos_x, &pos_y);
	if (ray->ray_dir_x < 0)
	{
		ray->step_x = -1;
		ray->side_dist_x = (pos_x - ray->map_x) * ray->delta_dist_x;
	}
	else
	{
		ray->step_x = 1;
		ray->side_dist_x = (ray->map_x + 1.0 - pos_x) * ray->delta_dist_x;
	}
	if (ray->ray_dir_y < 0)
	{
		ray->step_y = -1;
		ray->side_dist_y = (pos_y - ray->map_y) * ray->delta_dist_y;
	}
	else
	{
		ray->step_y = 1;
		ray->side_dist_y = (ray->map_y + 1.0 - pos_y) * ray->delta_dist_y;
	}
}

void	perform_dda(t_game *game, t_ray *ray, int x)
{
	init_steps_and_deltas(ray, &game->player, x);
	while (!ray->hit)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->side_dist_x += ray->delta_dist_x;
			ray->map_x += ray->step_x;
			ray->side = 0;
		}
		else
		{
			ray->side_dist_y += ray->delta_dist_y;
			ray->map_y += ray->step_y;
			ray->side = 1;
		}
		if (ray->map_x < 0 || ray->map_y < 0
			|| ray->map_y >= game->config.map.height
			|| ray->map_x >= game->config.map.width
			|| game->config.map.grid[ray->map_y][ray->map_x] == '1')
			ray->hit = 1;
	}
	if (ray->side == 0)
		ray->perp_wall_dist = ray->side_dist_x - ray->delta_dist_x;
	else
		ray->perp_wall_dist = ray->side_dist_y - ray->delta_dist_y;
}
