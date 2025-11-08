/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:17:29 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:18:38 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "./mlx.h"
#include "cub3d.h"
#include <stdio.h>

static int	render_frame(t_game *game)
{
	update_player_movement(game);
	raycaster(game);
	mlx_put_image_to_window(game->data.mlx, game->data.win, game->data.img, 0,
		0);
	return (0);
}

int	handle_close(t_game *cub3d)
{
	int	i;

	ft_mem_cleanup();
	if (cub3d->data.img)
		mlx_destroy_image(cub3d->data.mlx, cub3d->data.img);
	i = 0;
	while (i < 4)
	{
		if (cub3d->textures[i].img)
			mlx_destroy_image(cub3d->data.mlx, cub3d->textures[i].img);
		i++;
	}
	mlx_destroy_window(cub3d->data.mlx, cub3d->data.win);
	mlx_destroy_display(cub3d->data.mlx);
	ft_free(cub3d->data.mlx);
	exit(0);
}

void	error_exit(t_game *game, char *message)
{
	int	i;

	printf("Error: %s\n", message);
	ft_mem_cleanup();
	if (game && game->data.mlx)
	{
		if (game->data.img)
			mlx_destroy_image(game->data.mlx, game->data.img);
		i = 0;
		while (i < 4)
		{
			if (game->textures[i].img)
				mlx_destroy_image(game->data.mlx, game->textures[i].img);
			i++;
		}
		if (game->data.win)
			mlx_destroy_window(game->data.mlx, game->data.win);
		mlx_destroy_display(game->data.mlx);
		ft_free(game->data.mlx);
	}
	exit(1);
}

int	main(int argc, char **argv)
{
	t_game	game;

	ft_memset(&game, 0, sizeof(t_game));
	if (argc != 2)
		error_exit(NULL, "Usage: ./cub3d <map.cub>");
	if (!parse_config_file(&game, argv[1]))
		error_exit(&game, "Failed to parse config file");
	if (!init_game(&game))
		error_exit(&game, "Failed to initialize game");
	if (!init_textures(&game))
		error_exit(&game, "Failed to load textures");
	if (!init_player(&game))
		error_exit(&game, "Failed to initialize player");
	mlx_hook(game.data.win, 2, 1L << 0, handle_keypress, &game);
	mlx_hook(game.data.win, 3, 1L << 1, handle_keyrelease, &game);
	mlx_hook(game.data.win, 17, 0, handle_close, &game);
	mlx_loop_hook(game.data.mlx, render_frame, &game);
	mlx_loop(game.data.mlx);
	return (0);
}
