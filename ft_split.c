/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: moucheml <moucheml@student.1337.ma>        +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/10/30 18:25:39 by moucheml          #+#    #+#             */
/*   Updated: 2026/10/31 13:33:48 by moucheml         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_count_words(char const *s, char c)
{
	size_t	i;
	size_t	count;

	i = 0;
	count = 0;
	while (s[i])
	{
		if (s[i] != c && (i == 0 || s[i - 1] == c))
			count++;
		i++;
	}
	return (count);
}

static void	ft_free_words(char **words, size_t count)
{
	while (count > 0)
		free(words[--count]);
	free(words);
}

static char	**ft_fill_words(char **words, char const *s, char c)
{
	size_t	i;
	size_t	start;
	size_t	j;

	i = 0;
	j = 0;
	while (s[i])
	{
		while (s[i] == c)
			i++;
		start = i;
		while (s[i] && s[i] != c)
			i++;
		if (i > start)
		{
			words[j] = ft_substr(s, start, i - start);
			if (!words[j])
				return (ft_free_words(words, j), NULL);
			j++;
		}
	}
	return (words);
}

char	**ft_split(char const *s, char c)
{
	char	**words;
	size_t	count;

	if (!s)
		return (NULL);
	count = ft_count_words(s, c);
	if (count == (size_t)-1)
		return (NULL);
	words = ft_calloc(count + 1, sizeof(char *));
	if (!words)
		return (NULL);
	return (ft_fill_words(words, s, c));
}
