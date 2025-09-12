/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   v_intersection.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/29 11:00:55 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/09 10:32:45 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

int	v_steps(t_game *game, int i, int ray_right)
{
	double	check_x;
	double	check_y;

	game->raycast.ray[i].next_x = game->raycast.ray[i].point_x;
	game->raycast.ray[i].next_y = game->raycast.ray[i].point_y;
	game->raycast.ray[i].ver_dist = INFINITY;
	while (1)
	{
		check_x = game->raycast.ray[i].next_x;
		if (!ray_right)
			check_x--;
		check_y = game->raycast.ray[i].next_y;
		if (has_wall_at(game, check_x, check_y))
		{
			game->raycast.ray[i].v_wallhit_x = game->raycast.ray[i].next_x;
			game->raycast.ray[i].v_wallhit_y = game->raycast.ray[i].next_y;
			game->raycast.ray[i].ver_dist = points_distance(game->player.pos_x,
					game->player.pos_y, game->raycast.ray[i].v_wallhit_x,
					game->raycast.ray[i].v_wallhit_y);
			return (1);
		}
		game->raycast.ray[i].next_x += game->raycast.ray[i].x_step;
		game->raycast.ray[i].next_y += game->raycast.ray[i].y_step;
	}
	return (0);
}

void	v_ray_direction(t_game *game, int i)
{
	if (game->raycast.ray[i].ray_angle > 0
		&& game->raycast.ray[i].ray_angle < M_PI)
	{
		game->raycast.ray[i].ray_down = 1;
	}
	else
		game->raycast.ray[i].ray_down = 0;
	if (game->raycast.ray[i].ray_angle < 0.5 * M_PI
		|| game->raycast.ray[i].ray_angle > 1.5 * M_PI)
	{
		game->raycast.ray[i].ray_right = 1;
	}
	else
		game->raycast.ray[i].ray_right = 0;
}

int	v_intersection(t_game *game, int i)
{
	v_ray_direction(game, i);
	game->raycast.ray[i].point_x = floor(game->player.pos_x / TILE_SIZE)
		* TILE_SIZE;
	if (game->raycast.ray[i].ray_right)
		game->raycast.ray[i].point_x += TILE_SIZE;
	game->raycast.ray[i].point_y = game->player.pos_y
		+ (game->raycast.ray[i].point_x - game->player.pos_x)
		* tan(game->raycast.ray[i].ray_angle);
	game->raycast.ray[i].x_step = TILE_SIZE;
	if (!game->raycast.ray[i].ray_right)
		game->raycast.ray[i].x_step *= -1;
	game->raycast.ray[i].y_step = TILE_SIZE
		* tan(game->raycast.ray[i].ray_angle);
	if (!game->raycast.ray[i].ray_down && game->raycast.ray[i].y_step > 0)
		game->raycast.ray[i].y_step *= -1;
	if (game->raycast.ray[i].ray_down && game->raycast.ray[i].y_step < 0)
		game->raycast.ray[i].y_step *= -1;
	return (v_steps(game, i, game->raycast.ray[i].ray_right));
}
