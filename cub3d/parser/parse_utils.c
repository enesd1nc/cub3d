/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_utils.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:28:02 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:33:00 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	validate_color_chars(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] != '0' && str[i] != '1' && str[i] != '2' && str[i] != '3'
			&& str[i] != '4' && str[i] != '5' && str[i] != '6' && str[i] != '7'
			&& str[i] != '8' && str[i] != '9' && str[i] != ',' && str[i] != ' '
			&& str[i] != '\t')
			return (0);
		i++;
	}
	return (1);
}

int	validate_comma_count(char *str)
{
	int	comma_count;
	int	i;

	comma_count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == ',')
		{
			comma_count++;
			if (str[i + 1] == ',')
				return (0);
		}
		i++;
	}
	return (comma_count == 2);
}

char	*extract_color_string(char *line, char **identifier)
{
	int		i;
	char	*start;

	i = 0;
	while (line[i] && ft_isspace(line[i]))
		i++;
	*identifier = line + i;
	if (line[i] != 'F' && line[i] != 'C')
		return (NULL);
	i++;
	while (line[i] && ft_isspace(line[i]))
		i++;
	start = line + i;
	return (start);
}
