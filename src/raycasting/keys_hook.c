/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   keys_hook.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/28 17:57:02 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/13 12:09:07 by aelbouz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	key_press_hook(int keycode, t_game *game)
{
	if (keycode == 53)
	{
		mlx_cleanup(game);
		free_game(game);
		if (game->raycast.ray)
			free(game->raycast.ray);
		free(game);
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

int	close_window(t_game *game)
{
	mlx_cleanup(game);
	free_game(game);
	if (game->raycast.ray)
		free(game->raycast.ray);
	free(game);
	exit(0);
}
