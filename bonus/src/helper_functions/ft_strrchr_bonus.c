/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 08:39:24 by aelbouz           #+#    #+#             */
/*   Updated: 2025/09/09 10:31:30 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

char	*ft_strrchr(const char *s, int c)
{
	size_t	i;

	i = ft_strlen(s);
	if ((char )c == '\0')
		return ((char *)&s[i]);
	while (i > 0)
	{
		if (s[i] == (char )c)
			return ((char *)&s[i]);
		i--;
	}
	if (s[0] == (char )c)
		return ((char *)&s[0]);
	return (NULL);
}
