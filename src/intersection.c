/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   intersection.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/27 14:29:51 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/27 14:42:03 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	h_steps(t_game *game, int i, int ray_down)
{
	double	check_x;
	double	check_y;

	game->raycast.ray[i].next_point_x = game->raycast.ray[i].point_x;
	game->raycast.ray[i].next_point_y = game->raycast.ray[i].point_y;
	game->raycast.ray[i].hor_dist = INFINITY;
	while (game->raycast.ray[i].next_point_x >= 0 && game->raycast.ray[i].next_point_x <= game->win_width && game->raycast.ray[i].next_point_y >= 0 && game->raycast.ray[i].next_point_y <= game->win_height)
	{
		check_x = game->raycast.ray[i].next_point_x;
		check_y = game->raycast.ray[i].next_point_y;
		if (!ray_down)
			check_y--;
		if (has_wall_at(game, check_x, check_y))
		{
			game->raycast.ray[i].hor_wallhit_x = game->raycast.ray[i].next_point_x;
			game->raycast.ray[i].hor_wallhit_y = game->raycast.ray[i].next_point_y;
			game->raycast.ray[i].hor_dist = points_distance(game->player.pos_x, game->player.pos_y, game->raycast.ray[i].hor_wallhit_x, game->raycast.ray[i].hor_wallhit_y);
			return (1);
		}
		game->raycast.ray[i].next_point_x += game->raycast.ray[i].x_step;
		game->raycast.ray[i].next_point_y += game->raycast.ray[i].y_step;
	}
	return (0);
}

int	h_intersection(t_game *game, int i)
{
	int		ray_down;
	int		ray_right;

	if (game->raycast.ray[i].ray_angle > 0 && game->raycast.ray[i].ray_angle < M_PI)
		ray_down = 1;
	else
		ray_down = 0;
	if (game->raycast.ray[i].ray_angle < 0.5 * M_PI || game->raycast.ray[i].ray_angle > 1.5 * M_PI)
		ray_right = 1;
	else
		ray_right = 0;
	game->raycast.ray[i].point_y = floor(game->player.pos_y / game->tile_size) * game->tile_size;
	if (ray_down)
		game->raycast.ray[i].point_y += game->tile_size;
	game->raycast.ray[i].point_x = game->player.pos_x + (game->raycast.ray[i].point_y - game->player.pos_y) / tan(game->raycast.ray[i].ray_angle);
	game->raycast.ray[i].y_step = game->tile_size;
	if (!ray_down)
		game->raycast.ray[i].y_step *= -1;
	game->raycast.ray[i].x_step = game->tile_size / tan(game->raycast.ray[i].ray_angle);
	if (!ray_right && game->raycast.ray[i].x_step > 0)
		game->raycast.ray[i].x_step *= -1;
	if (ray_right && game->raycast.ray[i].x_step < 0)
		game->raycast.ray[i].x_step *= -1;
	return (h_steps(game, i, ray_down));
}

int	v_steps(t_game *game, int i, int ray_right)
{
	double	check_x;
	double	check_y;

	game->raycast.ray[i].next_point_x = game->raycast.ray[i].point_x;
	game->raycast.ray[i].next_point_y = game->raycast.ray[i].point_y;
	game->raycast.ray[i].ver_dist = INFINITY;
	while (game->raycast.ray[i].next_point_x >= 0 && game->raycast.ray[i].next_point_x <= game->win_width && game->raycast.ray[i].next_point_y >= 0 && game->raycast.ray[i].next_point_y <= game->win_height)
	{
		check_x = game->raycast.ray[i].next_point_x;
		if (!ray_right)
			check_x--;
		check_y = game->raycast.ray[i].next_point_y;
		if (has_wall_at(game, check_x, check_y))
		{
			game->raycast.ray[i].ver_wallhit_x = game->raycast.ray[i].next_point_x;
			game->raycast.ray[i].ver_wallhit_y = game->raycast.ray[i].next_point_y;
			game->raycast.ray[i].ver_dist = points_distance(game->player.pos_x, game->player.pos_y, game->raycast.ray[i].ver_wallhit_x, game->raycast.ray[i].ver_wallhit_y);
			return (1);
		}
		game->raycast.ray[i].next_point_x += game->raycast.ray[i].x_step;
		game->raycast.ray[i].next_point_y += game->raycast.ray[i].y_step;
	}
	return (0);
}

int	v_intersection(t_game *game, int i)
{
	int		ray_down;
	int		ray_right;

	if (game->raycast.ray[i].ray_angle > 0 && game->raycast.ray[i].ray_angle < M_PI)
		ray_down = 1;
	else
		ray_down = 0;
	if (game->raycast.ray[i].ray_angle < 0.5 * M_PI || game->raycast.ray[i].ray_angle > 1.5 * M_PI)
		ray_right = 1;
	else
		ray_right = 0;
	game->raycast.ray[i].point_x = floor(game->player.pos_x / game->tile_size) * game->tile_size;
	if (ray_right)
		game->raycast.ray[i].point_x += game->tile_size;
	game->raycast.ray[i].point_y = game->player.pos_y + (game->raycast.ray[i].point_x - game->player.pos_x) * tan(game->raycast.ray[i].ray_angle);
	game->raycast.ray[i].x_step = game->tile_size;
	if (!ray_right)
		game->raycast.ray[i].x_step *= -1;
	game->raycast.ray[i].y_step = game->tile_size * tan(game->raycast.ray[i].ray_angle);
	if (!ray_down && game->raycast.ray[i].y_step > 0)
		game->raycast.ray[i].y_step *= -1;
	if (ray_down && game->raycast.ray[i].y_step < 0)
		game->raycast.ray[i].y_step *= -1;
	return (v_steps(game, i, ray_right));
}
