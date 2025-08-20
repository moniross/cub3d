/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putendl_fd.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/30 10:12:24 by mofouzi           #+#    #+#             */
/*   Updated: 2025/01/23 20:12:03 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_putendl_fd(char *s, int fd)
{	
	size_t	len;
	size_t	total_len;
	char	*buffer;

	if (fd < 0 || !s)
		return ;
	len = ft_strlen(s);
	total_len = len + 1;
	buffer = (char *)malloc(total_len + 1);
	if (!buffer)
		return ;
	ft_strlcpy(buffer, s, total_len + 1);
	ft_strlcat(buffer, "\n", total_len + 1);
	write(fd, buffer, total_len);
	free(buffer);
}
