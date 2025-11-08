/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   newline.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:32:16 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 13:34:47 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

static int	check_config_end(char *content, int i, int *found_config_end)
{
	if (!(*found_config_end))
	{
		if ((i == 0 || content[i - 1] == '\n') && !(content[i] == 'N'
				|| content[i] == 'S' || content[i] == 'W'
				|| content[i] == 'E' || content[i] == 'F'
				|| content[i] == 'C' || content[i] == '\n'
				|| content[i] == ' '))
			*found_config_end = 1;
	}
	if (*found_config_end && (content[i] == '1' || content[i] == '0'))
		return (1);
	return (0);
}

static int	check_double_newline(char *content, int i)
{
	int	j;

	if (content[i] == '\n' && content[i + 1] == '\n')
	{
		j = i + 2;
		while (content[j] && (content[j] == '\n' || content[j] == ' '))
			j++;
		if (content[j] == '1' || content[j] == '0')
			return (0);
	}
	return (1);
}

int	check_map_newline(char *content)
{
	int	i;
	int	in_map;
	int	found_config_end;

	i = 0;
	in_map = 0;
	found_config_end = 0;
	while (content[i])
	{
		if (check_config_end(content, i, &found_config_end))
			in_map = 1;
		if (in_map && !check_double_newline(content, i))
			return (0);
		i++;
	}
	return (1);
}
