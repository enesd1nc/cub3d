/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   free.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:37:02 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 13:38:19 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	free_map_grid(t_game *cub3d, int height)
{
	int	i;

	i = 0;
	while (i < height)
	{
		ft_free(cub3d->config.map.grid[i]);
		i++;
	}
	ft_free(cub3d->config.map.grid);
}

void	free_lines(char **lines)
{
	int	i;

	if (!lines)
		return ;
	i = 0;
	while (lines[i])
		ft_free(lines[i++]);
	ft_free(lines);
}
