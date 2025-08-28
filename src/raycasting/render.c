/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:58:20 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/28 16:31:00 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	render_ceiling_floor(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->win_height)
	{
		x = 0;
		while (x < game->win_width)
		{
			if (y < game->win_height / 2)
				my_mlx_pixel_put(game, x, y, game->ceiling_color);
			else
				my_mlx_pixel_put(game, x, y, game->floor_color);
			x++;
		}
		y++;
	}
}

int	render_3d_walls(t_game *game, int i)
{
	double	correct_wall_dist;
	double	dist_to_projection;
	double	projected_wall_height;
	int		y;

	correct_wall_dist = game->raycast.ray[i].distance * cos(game->raycast.ray[i].ray_angle - game->player.rot_angle);
	if (correct_wall_dist < 0.0001)
		correct_wall_dist = 0.0001;
	dist_to_projection = (game->win_width / 2) / tan(game->raycast.fov / 2);
	projected_wall_height = ((TILE_SIZE / correct_wall_dist) * dist_to_projection);
	game->raycast.wallTopPixel = (game->win_height / 2) - (projected_wall_height / 2);
	game->raycast.wallBottomPixel = (game->win_height / 2) + (projected_wall_height / 2);
	if (game->raycast.wallTopPixel < 0)
		game->raycast.wallTopPixel = 0;
	if (game->raycast.wallBottomPixel > game->win_height)
		game->raycast.wallBottomPixel = game->win_height;
	y = game->raycast.wallTopPixel;
	while (y < game->raycast.wallBottomPixel)
	{
		if (game->raycast.ray[i].hit_ver_or_hor == 0)
			my_mlx_pixel_put(game, i, y, 0x00808080);
		else
			my_mlx_pixel_put(game, i, y, 0x00CCCCCC);
		y++;
	}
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

int	key_press_hook(int keycode, t_game *game)
{
	if (keycode == 53)
	{
		free_game(game);
		exit(0);
	}
	else if (keycode == 13)
		game->player.walk_dir = 1;
	else if (keycode == 1)
		game->player.walk_dir = -1;
	else if (keycode == 0)
		game->player.move_left_right = -1;
	else if (keycode == 2)
		game->player.move_left_right = 1;
	else if (keycode == 123)
		game->player.turn_dir = -1;
	else if (keycode == 124)
		game->player.turn_dir = 1;
	return (0);
}

int	key_release_hook(int keycode, t_game *game)
{
	if (keycode == 13 || keycode == 1)
		game->player.walk_dir = 0;
	else if (keycode == 0 || keycode == 2)
		game->player.move_left_right = 0;
	else if (keycode == 123 || keycode == 124)
		game->player.turn_dir = 0;
	return (0);
}

int close_window(t_game *game)
{
	free_game(game);
	exit(0);
}
