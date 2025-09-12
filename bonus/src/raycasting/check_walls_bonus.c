/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_walls_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 11:07:28 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/09 10:32:25 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

int	is_not_wall(t_game *game, long x, long y)
{
	int		i;
	int		j;

	i = floor(x / TILE_SIZE);
	j = floor(y / TILE_SIZE);
	if (j < 0 || j >= game->map->height_map)
		return (1);
	if (i < 0 || i >= (int)ft_strlen(game->map->map[j]))
		return (1);
	if (game->map->map[j][i] != '1')
	{
		return (1);
	}
	return (0);
}
