/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_color.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:26:40 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 13:27:38 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_valid_rgb_parts(char **rgb)
{
	int	count;
	int	i;

	count = 0;
	i = 0;
	while (rgb[i])
	{
		if (ft_strlen(rgb[i]) > 0)
			count++;
		i++;
	}
	return (count);
}

static void	extract_valid_rgb_parts(char **rgb, char **valid)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (rgb[i] && j < 3)
	{
		if (ft_strlen(rgb[i]) > 0)
			valid[j++] = rgb[i];
		i++;
	}
}

static int	validate_rgb_values(char **rgb, int *vals)
{
	char	*valid[3];

	extract_valid_rgb_parts(rgb, valid);
	vals[0] = ft_atoi_strict(valid[0]);
	vals[1] = ft_atoi_strict(valid[1]);
	vals[2] = ft_atoi_strict(valid[2]);
	if (vals[0] == -1 || vals[1] == -1 || vals[2] == -1)
		return (0);
	if (vals[0] < 0 || vals[0] > 255 || vals[1] < 0 || vals[1] > 255
		|| vals[2] < 0 || vals[2] > 255)
		return (0);
	return (1);
}

static int	create_rgb(int r, int g, int b)
{
	return (r << 16 | g << 8 | b);
}

int	parse_color(t_game *cub3d, char *line)
{
	char	*identifier;
	char	*color_str;
	char	**rgb;
	int		vals[3];

	color_str = extract_color_string(line, &identifier);
	if (!color_str)
		return (0);
	if (!validate_color_chars(color_str))
		return (0);
	if (!validate_comma_count(color_str))
		return (0);
	rgb = ft_split(color_str, ',');
	if (!rgb || count_valid_rgb_parts(rgb) != 3)
		return (free_parts(rgb), 0);
	if (!validate_rgb_values(rgb, vals))
		return (free_parts(rgb), 0);
	if (identifier[0] == 'F')
		cub3d->config.floor_color = create_rgb(vals[0], vals[1], vals[2]);
	else if (identifier[0] == 'C')
		cub3d->config.ceiling_color = create_rgb(vals[0], vals[1], vals[2]);
	else
		return (free_parts(rgb), 0);
	return (free_parts(rgb), 1);
}
