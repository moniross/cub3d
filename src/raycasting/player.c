/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:58:23 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/28 16:11:00 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	player_direction(t_game *game)
{
	if (game->player_position == NORTH)
	{
		game->player.dir_x = 0;
		game->player.dir_y = -1;
		game->player.rot_angle = (3 * M_PI) / 2;
	}
	else if (game->player_position == SOUTH)
	{
		game->player.dir_x = 0;
		game->player.dir_y = 1;
		game->player.rot_angle = M_PI / 2;
	}
	else if (game->player_position == EAST)
	{
		game->player.dir_x = 1;
		game->player.dir_y = 0;
		game->player.rot_angle = 0;
	}
	else if (game->player_position == WEST)
	{
		game->player.dir_x = -1;
		game->player.dir_y = 0;
		game->player.rot_angle = M_PI;
	}
}

void	init_player(t_game *game)
{
	player_direction(game);
	game->player.turn_dir = 0;
	game->player.walk_dir = 0;
	game->player.move_speed = 2.0;
	game->player.rot_speed = 2 * (M_PI / 180);
	game->player.pos_x = game->map->pos_x;
	game->player.pos_y = game->map->pos_y;
}

int	is_not_wall(t_game *game, long x, long y)
{
	int		i;
	int		j;

	if (x < 0 || x >= game->win_width || y < 0 || y >= game->win_height)
		return (1);
	i = floor(x / TILE_SIZE);
	j = floor(y / TILE_SIZE);
	if (i < 0 || i >= game->map->width_map
		|| j < 0 || j >= game->map->height_map)
	{
		return (1);
	}
	if (game->map->map[j][i] != '1')
	{
		return (1);
	}
	return (0);
}

void	move_player(t_game *game)
{
	double	move_step;
	double	new_x;
	double	new_y;

	if (game->player.walk_dir == 1 || game->player.walk_dir == -1)
	{
		move_step = game->player.walk_dir * game->player.move_speed;
		new_x = game->player.pos_x + cos(game->player.rot_angle) * move_step;
		new_y = game->player.pos_y + sin(game->player.rot_angle) * move_step;
		if (is_not_wall(game, new_x, new_y))
		{
			game->player.pos_x = new_x;
			game->player.pos_y = new_y;
		}
	}
	if (game->player.move_left_right == 1 || game->player.move_left_right == -1)
	{
		move_step = game->player.move_left_right * game->player.move_speed;
		new_x = game->player.pos_x + cos(game->player.rot_angle + M_PI / 2) * move_step;
		new_y = game->player.pos_y + sin(game->player.rot_angle + M_PI / 2) * move_step;
		if (is_not_wall(game, new_x, new_y))
		{
			game->player.pos_x = new_x;
			game->player.pos_y = new_y;
		}
	}
}

void	update_player(t_game *game)
{
	if (game->player.turn_dir != 0)
	{
		game->player.rot_angle += game->player.turn_dir * game->player.rot_speed;
		if (game->player.rot_angle < 0)
			game->player.rot_angle += 2 * M_PI;
		if (game->player.rot_angle > 2 * M_PI)
			game->player.rot_angle -= 2 * M_PI;
	}
	move_player(game);
}
