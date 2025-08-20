/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/23 10:20:44 by mofouzi           #+#    #+#             */
/*   Updated: 2024/11/07 15:57:01 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dst, const void *src, size_t n)
{
	size_t		i;
	const char	*src_str;

	src_str = (const char *)src;
	if (!dst && !src)
		return (NULL);
	i = 0;
	if ((char *)dst > src_str)
	{
		while (n > 0)
		{
			n--;
			((char *)dst)[n] = src_str[n];
		}
	}
	else
	{
		while (i < n)
		{
			((char *)dst)[i] = src_str[i];
			i++;
		}
	}
	return (dst);
}
