/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_cub3d.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:04:38 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 13:04:41 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./mlx.h"
#include "cub3d.h"

int	init_game(t_game *game)
{
	game->data.mlx = mlx_init();
	if (!game->data.mlx)
		return (error_exit(game, "Failed to initialize mlx"), 0);
	game->data.win = mlx_new_window(game->data.mlx, WINDOW_WIDTH, WINDOW_HEIGHT,
			"cub3D");
	if (!game->data.win)
		return (error_exit(game, "Failed to create window"), 0);
	game->data.img = mlx_new_image(game->data.mlx, WINDOW_WIDTH, WINDOW_HEIGHT);
	if (!game->data.img)
		return (error_exit(game, "Failed to create image"), 0);
	game->data.addr = mlx_get_data_addr(game->data.img,
			&game->data.bits_per_pixel, &game->data.line_length,
			&game->data.endian);
	return (1);
}

int	init_textures(t_game *game)
{
	if (!load_texture(game, &game->textures[NORTH], game->config.no_texture))
		return (0);
	if (!load_texture(game, &game->textures[SOUTH], game->config.so_texture))
		return (0);
	if (!load_texture(game, &game->textures[EAST], game->config.ea_texture))
		return (0);
	if (!load_texture(game, &game->textures[WEST], game->config.we_texture))
		return (0);
	return (1);
}

int	load_texture(t_game *game, t_texture *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(game->data.mlx, path, &texture->width,
			&texture->height);
	if (!texture->img)
		return (0);
	texture->addr = mlx_get_data_addr(texture->img, &texture->bits_per_pixel,
			&texture->line_length, &texture->endian);
	return (1);
}
