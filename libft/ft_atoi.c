/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_atoi.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/24 18:08:51 by mofouzi           #+#    #+#             */
/*   Updated: 2025/02/22 15:20:03 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h" 

static void	ft_helper(const char *str, int *i, int *sign)
{
	while (str[*i] == 32 || (str[*i] >= 9 && str[*i] <= 13))
		(*i)++;
	if (str[*i] == '-' || str[*i] == '+')
	{
		if (str[*i] == '-')
			*sign = -1;
		(*i)++;
	}
}

int	ft_atoi(const char *str)
{
	long	res;
	int		i;
	int		sign;
	long	check_max;

	sign = 1;
	i = 0;
	res = 0;
	ft_helper(str, &i, &sign);
	check_max = 0;
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = (res * 10) + str[i] - '0';
		if (res < check_max)
		{
			if (sign == -1)
				return (0);
			else
				return (-1);
		}
		check_max = res;
		i++;
	}
	return (sign * res);
}
