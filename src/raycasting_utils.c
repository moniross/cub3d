/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting_utils.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 17:11:08 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/27 16:51:26 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	init_rays(t_game *game)
{
	game->raycast.ray_per_col = 1;
	game->raycast.ray_num = game->win_width / game->raycast.ray_per_col;
	game->raycast.fov = 60 * (M_PI / 180);
}

double	points_distance(double x1, double y1, double x2, double y2)
{
	return (sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
}

int	has_wall_at(t_game *game, double x, double y)
{
	int	map_grid_x;
	int	map_grid_y;

	if (x < 0 || x >= game->win_width || y < 0 || y >= game->win_height)
		return (1);
	map_grid_x = floor(x / TILE_SIZE);
	map_grid_y = floor(y / TILE_SIZE);
	if (map_grid_x < 0 || map_grid_x >= game->map->width_map
		|| map_grid_y < 0 || map_grid_y >=  game->map->height_map)
	{
		return (1);
	}
	if (game->map->map[map_grid_y][map_grid_x] == '1')
		return (1);
	return (0);
}

int	init_mlx(t_game *game)
{
	game->mlx = mlx_init();
	if (!game->mlx)
		return (0);
	game->win = mlx_new_window(game->mlx,
			game->win_width, game->win_height, "cub3d");
	if (!game->win)
		return (0);
	game->img.mlx_img = mlx_new_image(game->mlx,
			game->win_width, game->win_height);
	if (!game->img.mlx_img)
		return (0);
	game->img.addr = mlx_get_data_addr(game->img.mlx_img,
			&game->img.bits_per_pixel, &game->img.line_len, &game->img.endian);
	return (1);
}

void	my_mlx_pixel_put(t_game *game, int x, int y, int color)
{
	char	*dst;

	dst = game->img.addr
		+ (y * game->img.line_len) + x * (game->img.bits_per_pixel / 8);
	*(int *)dst = color;
}
