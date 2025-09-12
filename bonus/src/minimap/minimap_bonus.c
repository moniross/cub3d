/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/09 11:11:24 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/12 18:13:18 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

void	render_square(t_game *game, int x, int y, int color)
{
	int	i;
	int	j;

	j = 0;
	while (j < 8)
	{
		i = 0;
		while (i < 8)
		{
			my_mlx_pixel_put(game, x * 8 + i, y * 8 + j, color);
			i++;
		}
		j++;
	}
}

void	render_player(t_game *game, int x, int y, int color)
{
	int	i;
	int	j;

	j = -2;
	while (j <= 2)
	{
		i = -2;
		while (i <= 2)
		{
			my_mlx_pixel_put(game, x / 4 + i, y / 4 + j, color);
			i++;
		}
		j++;
	}
}

void	render_minimap(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (game->map->map[y])
	{
		x = 0;
		while (x < (int)ft_strlen(game->map->map[y]))
		{
			if (game->map->map[y][x] == '1')
				render_square(game, x, y, 0x470005);
			if (game->map->map[y][x] == '0')
				render_square(game, x, y, 0xCFC102);
			if (game->map->map[y][x] == 'N'
				|| game->map->map[y][x] == 'S'
				|| game->map->map[y][x] == 'E'
				|| game->map->map[y][x] == 'W')
			{
				render_square(game, x, y, 0xCFC102);
			}
			x++;
		}
		y++;
	}
	render_player(game, game->player.pos_x, game->player.pos_y, 0xFA0202);
}
