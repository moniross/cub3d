/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split_utils.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/29 00:31:42 by mofouzi           #+#    #+#             */
/*   Updated: 2025/01/29 00:42:14 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	is_quote(char c)
{
	return (c == '\'' || c == '\"');
}

int	calculate_length(char const *src, int start, int end)
{
	int	len;
	int	i;
	int	in_quotes;

	len = 0;
	i = start;
	in_quotes = 0;
	while (i < end)
	{
		if (is_quote(src[i]))
			in_quotes = !in_quotes;
		else
			len++;
		i++;
	}
	return (len);
}

void	copy_without_quotes(char *dest, char const *src, int start, int end)
{
	int		i;
	int		j;
	int		in_quotes;

	i = start;
	j = 0;
	in_quotes = 0;
	while (i < end)
	{
		if (is_quote(src[i]))
			in_quotes = !in_quotes;
		else
			dest[j++] = src[i];
		i++;
	}
	dest[j] = '\0';
}

char	*ft_fill(char const *src, int start, int end)
{
	char	*dest;
	int		len;

	len = calculate_length(src, start, end);
	dest = malloc((len + 1) * sizeof(char));
	if (!dest)
		return (NULL);
	copy_without_quotes(dest, src, start, end);
	return (dest);
}
