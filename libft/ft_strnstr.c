/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 15:14:15 by mofouzi           #+#    #+#             */
/*   Updated: 2024/10/30 16:16:32 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strnstr(const char *haystack, const char *needle, size_t len)
{
	size_t	ha_index;
	size_t	ne_index;
	size_t	ne_len;

	ne_len = ft_strlen(needle);
	ha_index = 0;
	if (ne_len == 0)
		return ((char *)&haystack[ha_index]);
	while (ha_index < len && haystack[ha_index] != '\0'
		&& ha_index + ne_len <= len)
	{
		ne_index = 0;
		while (ne_index < ne_len)
		{
			if (haystack[ha_index + ne_index] != needle[ne_index])
				break ;
			if (ne_index == ne_len - 1)
				return ((char *)&haystack[ha_index]);
			ne_index++;
		}
		ha_index++;
	}
	return (NULL);
}
