/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: yayiker <yayiker@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:35:51 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:54:58 by yayiker          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_players_and_check_chars(t_game *cub3d, int y)
{
	int	x;
	int	player_count;

	player_count = 0;
	while (++y < cub3d->config.map.height)
	{
		x = -1;
		while (++x < cub3d->config.map.width)
		{
			if (cub3d->config.map.grid[y][x] == 'N' ||
				cub3d->config.map.grid[y][x] == 'S' ||
				cub3d->config.map.grid[y][x] == 'E' ||
				cub3d->config.map.grid[y][x] == 'W')
				player_count++;
			if (cub3d->config.map.grid[y][x] != '0' &&
				cub3d->config.map.grid[y][x] != '1' &&
				cub3d->config.map.grid[y][x] != 'N' &&
				cub3d->config.map.grid[y][x] != 'S' &&
				cub3d->config.map.grid[y][x] != 'E' &&
				cub3d->config.map.grid[y][x] != 'W' &&
				cub3d->config.map.grid[y][x] != ' ')
				return (-1);
		}
	}
	return (player_count);
}

static int	is_valid_cell(char c)
{
	return (c == '0' || c == 'N' || c == 'S' || c == 'E' || c == 'W');
}

static int	flood_fill_check(t_game *cub3d, char **visited, int y, int x)
{
	if (y < 0 || y >= cub3d->config.map.height || x < 0
		|| x >= cub3d->config.map.width)
		return (0);
	if (cub3d->config.map.grid[y][x] == ' ')
		return (0);
	if (cub3d->config.map.grid[y][x] == '1' || visited[y][x])
		return (1);
	if (!is_valid_cell(cub3d->config.map.grid[y][x]))
		return (0);
	visited[y][x] = 1;
	if (!flood_fill_check(cub3d, visited, y - 1, x))
		return (0);
	if (!flood_fill_check(cub3d, visited, y + 1, x))
		return (0);
	if (!flood_fill_check(cub3d, visited, y, x - 1))
		return (0);
	if (!flood_fill_check(cub3d, visited, y, x + 1))
		return (0);
	return (1);
}

static char	**create_visited_array(t_game *cub3d)
{
	char	**visited;
	int		i;
	int		j;

	visited = ft_malloc(cub3d->config.map.height * sizeof(char *));
	if (!visited)
		return (NULL);
	i = -1;
	while (++i < cub3d->config.map.height)
	{
		visited[i] = ft_malloc(cub3d->config.map.width);
		if (!visited[i])
			return (NULL);
		j = -1;
		while (++j < cub3d->config.map.width)
			visited[i][j] = 0;
	}
	return (visited);
}

int	validate_map(t_game *cub3d)
{
	int		player_count;
	char	**visited;

	if (cub3d->config.map.height < 3 || cub3d->config.map.width < 3)
		return (0);
	player_count = count_players_and_check_chars(cub3d, -1);
	if (player_count != 1)
		return (0);
	visited = create_visited_array(cub3d);
	if (!visited)
		return (0);
	if (!flood_fill_check(cub3d, visited, cub3d->config.map.player_y,
			cub3d->config.map.player_x))
		return (0);
	return (1);
}
