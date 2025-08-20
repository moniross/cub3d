/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/28 14:26:06 by mofouzi           #+#    #+#             */
/*   Updated: 2024/10/31 12:45:54 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_count(long nb)
{
	int	count;

	count = 0;
	if (nb < 0)
	{
		count = 1;
		nb = -nb;
	}
	if (nb == 0)
		return (1);
	else
	{
		while (nb > 0)
		{
			count++;
			nb = nb / 10;
		}
	}
	return (count);
}

static void	ft_process(char *str, int last_index, long nbr)
{
	int	flag;

	flag = 0;
	if (nbr < 0)
	{
		nbr = -nbr;
		flag = 1;
	}
	while (last_index >= 0)
	{
		str[last_index] = (nbr % 10) + '0';
		nbr = nbr / 10;
		if (nbr == 0)
			break ;
		last_index--;
	}
	if (flag == 1)
		str[0] = '-';
}

char	*ft_itoa(int n)
{
	char		*str;
	int			len;
	int			last_index;
	long		nbr;

	nbr = n;
	len = ft_count(nbr);
	str = malloc((len + 1) * sizeof(char));
	if (!str)
		return (NULL);
	last_index = len - 1;
	ft_process(str, last_index, nbr);
	str[len] = '\0';
	return (str);
}
