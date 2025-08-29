/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:58:20 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/29 11:55:33 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	render_ceiling_floor(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			if (y < WIN_HEIGHT / 2)
				my_mlx_pixel_put(game, x, y, game->ceiling_color);
			else
				my_mlx_pixel_put(game, x, y, game->floor_color);
			x++;
		}
		y++;
	}
}

void	draw_walls(t_game *game, int i)
{
	int	y;

	y = game->raycast.wallTopPixel;
	while (y < game->raycast.wallBottomPixel)
	{
		if (game->raycast.ray[i].hit_v_or_h == 0)
			my_mlx_pixel_put(game, i, y, 0x00808080);
		else
			my_mlx_pixel_put(game, i, y, 0x00CCCCCC);
		y++;
	}
}

int	render_3d_walls(t_game *game, int i)
{
	double	correct_wall_dist;
	double	dist_to_projection;
	double	projected_wall_height;

	correct_wall_dist = game->raycast.ray[i].distance
		* cos(game->raycast.ray[i].ray_angle - game->player.rot_angle);
	if (correct_wall_dist < 0.0001)
		correct_wall_dist = 0.0001;
	dist_to_projection = (WIN_WIDTH / 2)
		/ tan(game->raycast.fov / 2);
	projected_wall_height = ((TILE_SIZE
				/ correct_wall_dist) * dist_to_projection) * 0.5;
	game->raycast.wallTopPixel = (WIN_HEIGHT / 2)
		- (projected_wall_height / 2);
	game->raycast.wallBottomPixel = (WIN_HEIGHT / 2)
		+ (projected_wall_height / 2);
	if (game->raycast.wallTopPixel < 0)
		game->raycast.wallTopPixel = 0;
	if (game->raycast.wallBottomPixel > WIN_HEIGHT)
		game->raycast.wallBottomPixel = WIN_HEIGHT;
	draw_walls(game, i);
	return (0);
}

int	render_game(t_game *game)
{
	int	i;

	update_player(game);
	if (cast_rays(game))
		return (1);
	render_ceiling_floor(game);
	i = 0;
	while (i < game->raycast.ray_num)
	{
		render_3d_walls(game, i);
		i++;
	}
	mlx_put_image_to_window(game->mlx, game->win, game->img.mlx_img, 0, 0);
	return (0);
}
