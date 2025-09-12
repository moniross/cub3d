/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils_bonus.c                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 17:11:08 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/11 18:20:37 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

void	init_rays(t_game *game)
{
	game->raycast.ray_num = WIN_WIDTH;
	game->raycast.fov = 60 * (M_PI / 180);
	game->raycast.ray = NULL;
}

double	points_distance(double x1, double y1, double x2, double y2)
{
	return (sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
}

int	has_wall_at(t_game *game, double x, double y)
{
	int	i;
	int	j;

	i = floor(x / TILE_SIZE);
	j = floor(y / TILE_SIZE);
	if (j < 0 || j >= game->map->height_map)
		return (1);
	if (i < 0 || i >= (int)ft_strlen(game->map->map[j]))
		return (1);
	if (game->map->map[j][i] == '1')
		return (1);
	return (0);
}

int	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->win = mlx_new_window(game->mlx,
			WIN_WIDTH, WIN_HEIGHT, "cub3d");
	if (!game->win)
		return (0);
	game->img.img_ptr = mlx_new_image(game->mlx,
			WIN_WIDTH, WIN_HEIGHT);
	if (!game->img.img_ptr)
		return (0);
	game->img.addr = mlx_get_data_addr(game->img.img_ptr,
			&game->img.bits_per_pixel, &game->img.line_len, &game->img.endian);
	if (!game->img.addr)
	{
		mlx_destroy_image(game->mlx, game->img.img_ptr);
		return (0);
	}
	return (1);
}

void	my_mlx_pixel_put(t_game *game, int x, int y, int color)
{
	char	*dst;

	dst = game->img.addr
		+ (y * game->img.line_len) + x * (game->img.bits_per_pixel / 8);
	*(int *)dst = color;
}
