/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:17:58 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:18:15 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	init_texture_render_data(t_game *game, t_ray *ray)
{
	double	pos_x;
	double	pos_y;

	pos_x = game->player.x / TILE_SIZE;
	pos_y = game->player.y / TILE_SIZE;
	ray->line_height = (int)(WINDOW_HEIGHT / ray->perp_wall_dist);
	ray->draw_start = -ray->line_height / 2 + WINDOW_HEIGHT / 2;
	if (ray->draw_start < 0)
		ray->draw_start = 0;
	ray->draw_end = ray->line_height / 2 + WINDOW_HEIGHT / 2;
	if (ray->draw_end >= WINDOW_HEIGHT)
		ray->draw_end = WINDOW_HEIGHT - 1;
	if (ray->side == 0)
		ray->wall_x = pos_y + ray->perp_wall_dist * ray->ray_dir_y;
	else
		ray->wall_x = pos_x + ray->perp_wall_dist * ray->ray_dir_x;
	ray->wall_x -= (int)ray->wall_x;
}

void	select_wall_texture(t_game *game, t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->ray_dir_x > 0)
			ray->texture = &game->textures[EAST];
		else
			ray->texture = &game->textures[WEST];
	}
	else
	{
		if (ray->ray_dir_y > 0)
			ray->texture = &game->textures[SOUTH];
		else
			ray->texture = &game->textures[NORTH];
	}
}

void	compute_texture_coords(t_ray *ray)
{
	ray->tex_x = (int)(ray->wall_x * ray->texture->width);
	if ((ray->side == 0 && ray->ray_dir_x < 0) || (ray->side == 1
			&& ray->ray_dir_y > 0))
	{
		ray->tex_x = ray->texture->width - 1 - ray->tex_x;
	}
	ray->tex_step = (double)ray->texture->height / ray->line_height;
	ray->tex_start = (ray->draw_start - WINDOW_HEIGHT / 2 + ray->line_height
			/ 2) * ray->tex_step;
}

void	raycaster(t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WINDOW_WIDTH)
	{
		perform_dda(game, &ray, x);
		draw_vertical_line(game, &ray, x);
		x++;
	}
}
