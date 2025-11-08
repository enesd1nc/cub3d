/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:17:41 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:18:31 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

int	handle_keypress(int keycode, t_game *cub3d)
{
	if (keycode == KEY_W)
		cub3d->player.key_up = true;
	else if (keycode == KEY_S)
		cub3d->player.key_down = true;
	else if (keycode == KEY_A)
		cub3d->player.key_left = true;
	else if (keycode == KEY_D)
		cub3d->player.key_right = true;
	else if (keycode == KEY_LEFT)
		cub3d->player.left_rotate = true;
	else if (keycode == KEY_RIGHT)
		cub3d->player.right_rotate = true;
	else if (keycode == KEY_ESC)
		handle_close(cub3d);
	return (0);
}

int	handle_keyrelease(int keycode, t_game *cub3d)
{
	if (keycode == KEY_W)
		cub3d->player.key_up = false;
	else if (keycode == KEY_S)
		cub3d->player.key_down = false;
	else if (keycode == KEY_A)
		cub3d->player.key_left = false;
	else if (keycode == KEY_D)
		cub3d->player.key_right = false;
	else if (keycode == KEY_LEFT)
		cub3d->player.left_rotate = false;
	else if (keycode == KEY_RIGHT)
		cub3d->player.right_rotate = false;
	return (0);
}

void	rotate_left(t_game *cub3d)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = cub3d->player.dir_x;
	old_plane_x = cub3d->player.plane_x;
	cub3d->player.dir_x = cub3d->player.dir_x * cos(-ROTATION_SPEED)
		- cub3d->player.dir_y * sin(-ROTATION_SPEED);
	cub3d->player.dir_y = old_dir_x * sin(-ROTATION_SPEED) + cub3d->player.dir_y
		* cos(-ROTATION_SPEED);
	cub3d->player.plane_x = cub3d->player.plane_x * cos(-ROTATION_SPEED)
		- cub3d->player.plane_y * sin(-ROTATION_SPEED);
	cub3d->player.plane_y = old_plane_x * sin(-ROTATION_SPEED)
		+ cub3d->player.plane_y * cos(-ROTATION_SPEED);
	cub3d->player.angle -= ROTATION_SPEED;
	if (cub3d->player.angle < 0)
		cub3d->player.angle += 2 * PI;
}

void	rotate_right(t_game *cub3d)
{
	double	old_dir_x;
	double	old_plane_x;

	old_dir_x = cub3d->player.dir_x;
	old_plane_x = cub3d->player.plane_x;
	cub3d->player.dir_x = cub3d->player.dir_x * cos(ROTATION_SPEED)
		- cub3d->player.dir_y * sin(ROTATION_SPEED);
	cub3d->player.dir_y = old_dir_x * sin(ROTATION_SPEED) + cub3d->player.dir_y
		* cos(ROTATION_SPEED);
	cub3d->player.plane_x = cub3d->player.plane_x * cos(ROTATION_SPEED)
		- cub3d->player.plane_y * sin(ROTATION_SPEED);
	cub3d->player.plane_y = old_plane_x * sin(ROTATION_SPEED)
		+ cub3d->player.plane_y * cos(ROTATION_SPEED);
	cub3d->player.angle += ROTATION_SPEED;
	if (cub3d->player.angle >= 2 * PI)
		cub3d->player.angle -= 2 * PI;
}

void	update_player_movement(t_game *cub3d)
{
	if (cub3d->player.key_up)
		move_forward(cub3d);
	if (cub3d->player.key_down)
		move_backward(cub3d);
	if (cub3d->player.key_left)
		move_left(cub3d);
	if (cub3d->player.key_right)
		move_right(cub3d);
	if (cub3d->player.left_rotate)
		rotate_left(cub3d);
	if (cub3d->player.right_rotate)
		rotate_right(cub3d);
}
