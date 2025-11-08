/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_draw.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:17:53 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:18:19 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	draw_pixel_on_image(t_game *game, int color, int x, int y)
{
	char	*dst;

	dst = game->data.addr + (y * game->data.line_length + x
			* (game->data.bits_per_pixel / 8));
	*(int *)dst = color;
}

void	draw_texture_line(t_game *game, t_ray *ray, int x, int y)
{
	int		tex_y;
	int		color;
	char	*pixel;

	tex_y = (int)ray->tex_start;
	if (tex_y >= ray->texture->height)
		tex_y = ray->texture->height - 1;
	ray->tex_start += ray->tex_step;
	pixel = ray->texture->addr + (tex_y * ray->texture->line_length + ray->tex_x
			* (ray->texture->bits_per_pixel / 8));
	color = *(int *)pixel;
	draw_pixel_on_image(game, color, x, y);
}

void	draw_vertical_line(t_game *game, t_ray *ray, int x)
{
	int	y;

	init_texture_render_data(game, ray);
	select_wall_texture(game, ray);
	compute_texture_coords(ray);
	y = 0;
	while (y < WINDOW_HEIGHT)
	{
		if (y < ray->draw_start)
			draw_pixel_on_image(game, game->config.ceiling_color, x, y);
		else if (y <= ray->draw_end)
			draw_texture_line(game, ray, x, y);
		else
			draw_pixel_on_image(game, game->config.floor_color, x, y);
		y++;
	}
}
