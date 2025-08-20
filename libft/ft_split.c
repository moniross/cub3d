/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 15:33:11 by mofouzi           #+#    #+#             */
/*   Updated: 2025/01/29 01:06:26 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	count_words(char const *s, char c)
{
	int		count;
	int		i;
	char	quote;
	char	prev;

	count = 0;
	i = 0;
	quote = 0;
	prev = c;
	while (s[i])
	{
		if (is_quote(s[i]) && !quote)
			quote = s[i];
		else if (s[i] == quote)
			quote = 0;
		if (!quote)
		{
			if (prev == c && s[i] != c)
				count++;
			prev = s[i];
		}
		i++;
	}
	return (count);
}

static int	find_word_end(char const *s, char c, int end)
{
	char	quote;

	quote = 0;
	while (s[end])
	{
		if (is_quote(s[end]) && !quote)
		{
			quote = s[end];
			end++;
			continue ;
		}
		else if (s[end] == quote)
		{
			quote = 0;
			end++;
			continue ;
		}
		if (s[end] == c && !quote)
			break ;
		end++;
	}
	return (end);
}

static char	*process_word(char const *s, char c, int *start)
{
	int		end;
	char	*word;

	while (s[*start] && s[*start] == c)
		(*start)++;
	end = *start;
	end = find_word_end(s, c, end);
	word = ft_fill(s, *start, end);
	*start = end;
	return (word);
}

static char	**free_array(char **arr, int i)
{
	while (--i >= 0)
		free(arr[i]);
	free(arr);
	return (NULL);
}

char	**ft_split(char const *s, char c)
{
	char	**arr;
	int		i;
	int		start;
	int		word_count;

	if (!s)
		return (NULL);
	word_count = count_words(s, c);
	arr = malloc(sizeof(char *) * (word_count + 1));
	if (!arr)
		return (NULL);
	i = 0;
	start = 0;
	while (i < word_count)
	{
		arr[i] = process_word(s, c, &start);
		if (!arr[i])
			return (free_array(arr, i));
		i++;
	}
	arr[word_count] = NULL;
	return (arr);
}
