/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:12:35 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 13:12:37 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static int	count_words(const char *s, char c)
{
	int	count;
	int	in_word;

	count = 0;
	in_word = 0;
	while (*s)
	{
		if (*s != c && !in_word)
		{
			in_word = 1;
			count++;
		}
		else if (*s == c)
			in_word = 0;
		s++;
	}
	return (count);
}

static char	*get_word(const char *s, char c, int *start)
{
	int		word_start;
	int		word_len;
	char	*word;
	int		i;

	word_start = *start;
	while (s[*start] && s[*start] != c)
		(*start)++;
	word_len = *start - word_start;
	word = ft_malloc(word_len + 1);
	if (!word)
		return (NULL);
	i = 0;
	while (i < word_len)
	{
		word[i] = s[word_start + i];
		i++;
	}
	word[word_len] = '\0';
	return (word);
}

static int	fill_words(char **result, const char *s, char c, int word_count)
{
	int	i;
	int	start;

	i = 0;
	start = 0;
	while (i < word_count)
	{
		while (s[start] == c)
			start++;
		result[i] = get_word(s, c, &start);
		if (!result[i])
		{
			while (i > 0)
				ft_free(result[--i]);
			ft_free(result);
			return (0);
		}
		i++;
	}
	result[word_count] = NULL;
	return (1);
}

char	**ft_split(char const *s, char c)
{
	char	**result;
	int		word_count;

	if (!s)
		return (NULL);
	word_count = count_words(s, c);
	result = ft_malloc((word_count + 1) * sizeof(char *));
	if (!result)
		return (NULL);
	if (!fill_words(result, s, c, word_count))
		return (NULL);
	return (result);
}
