/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 11:34:27 by aelbouz           #+#    #+#             */
/*   Updated: 2025/09/09 10:30:57 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

static const char	*skip_whitespace(const char *str, int *sign)
{
	while (*str == ' ' || *str == '\n'
		|| *str == '\t' || *str == '\r'
		|| *str == '\v' || *str == '\f')
	{
		str++;
	}
	*sign = 1;
	if (*str == '-' || *str == '+')
	{
		if (*str == '-')
		{
			*sign = -1;
		}
		str++;
	}
	return (str);
}

int	ft_atoi(const char *str)
{
	long	check;
	long	result;
	int		sign;

	sign = 1;
	str = skip_whitespace(str, &sign);
	result = 0;
	while (*str >= '0' && *str <= '9')
	{
		check = result;
		result = result * 10 + (*str - '0');
		if (result / 10 != check)
		{
			if (sign == -1)
				return (0);
			return (-1);
		}
		str++;
	}
	return ((int)result * sign);
}
