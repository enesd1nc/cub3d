/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_wasd.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 14:17:36 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:17:38 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"
#include <math.h>

void	move_forward(t_game *cub3d)
{
	double	new_x;
	double	new_y;
	float	cos_angle;
	float	sin_angle;

	cos_angle = cos(cub3d->player.angle);
	sin_angle = sin(cub3d->player.angle);
	new_x = cub3d->player.x + cos_angle * MOVE_SPEED;
	new_y = cub3d->player.y + sin_angle * MOVE_SPEED;
	if (is_valid_position(cub3d, new_x, new_y))
	{
		cub3d->player.x = new_x;
		cub3d->player.y = new_y;
	}
}

void	move_backward(t_game *cub3d)
{
	double	new_x;
	double	new_y;
	float	cos_angle;
	float	sin_angle;

	cos_angle = cos(cub3d->player.angle);
	sin_angle = sin(cub3d->player.angle);
	new_x = cub3d->player.x - cos_angle * MOVE_SPEED;
	new_y = cub3d->player.y - sin_angle * MOVE_SPEED;
	if (is_valid_position(cub3d, new_x, new_y))
	{
		cub3d->player.x = new_x;
		cub3d->player.y = new_y;
	}
}

void	move_left(t_game *cub3d)
{
	double	new_x;
	double	new_y;
	float	cos_angle;
	float	sin_angle;

	cos_angle = cos(cub3d->player.angle);
	sin_angle = sin(cub3d->player.angle);
	new_x = cub3d->player.x + sin_angle * MOVE_SPEED;
	new_y = cub3d->player.y - cos_angle * MOVE_SPEED;
	if (is_valid_position(cub3d, new_x, new_y))
	{
		cub3d->player.x = new_x;
		cub3d->player.y = new_y;
	}
}

void	move_right(t_game *cub3d)
{
	double	new_x;
	double	new_y;
	float	cos_angle;
	float	sin_angle;

	cos_angle = cos(cub3d->player.angle);
	sin_angle = sin(cub3d->player.angle);
	new_x = cub3d->player.x - sin_angle * MOVE_SPEED;
	new_y = cub3d->player.y + cos_angle * MOVE_SPEED;
	if (is_valid_position(cub3d, new_x, new_y))
	{
		cub3d->player.x = new_x;
		cub3d->player.y = new_y;
	}
}
