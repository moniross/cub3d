/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 16:29:02 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/27 13:18:56 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	cast_ray(t_game *game, int i)
{
	h_intersection(game, i);
	v_intersection(game, i);
	game->raycast.ray[i].hit_ver_or_hor = 0;
	if (game->raycast.ray[i].hor_dist < game->raycast.ray[i].ver_dist)
	{
		game->raycast.ray[i].wall_hit_x = game->raycast.ray[i].hor_wallhit_x;
		game->raycast.ray[i].wall_hit_y = game->raycast.ray[i].hor_wallhit_y;
		game->raycast.ray[i].distance = game->raycast.ray[i].hor_dist;
		game->raycast.ray[i].hit_ver_or_hor = 1;
	}
	else
	{
		game->raycast.ray[i].wall_hit_x = game->raycast.ray[i].ver_wallhit_x;
		game->raycast.ray[i].wall_hit_y = game->raycast.ray[i].ver_wallhit_y;
		game->raycast.ray[i].distance = game->raycast.ray[i].ver_dist;
	}
	return (0);
}

int	cast_rays(t_game *game)
{
	int		i;

	if (game->raycast.ray)
		free(game->raycast.ray);
	game->raycast.ray = malloc(sizeof(t_ray) * game->raycast.ray_num);
	if (!game->raycast.ray)
	{
		printf("Memory allocation failed\n");
		return (1);
	}
	i = 0;
	while (i < game->raycast.ray_num)
	{
		game->raycast.ray[i].ray_angle = game->player.rot_angle - (game->raycast.fov / 2) + i * (game->raycast.fov / game->raycast.ray_num);
		if (game->raycast.ray[i].ray_angle < 0)
			game->raycast.ray[i].ray_angle += 2 * M_PI;
		if (game->raycast.ray[i].ray_angle > 2 * M_PI)
			game->raycast.ray[i].ray_angle -= 2 * M_PI;
		if (cast_ray(game, i))
			return (1);
		i++;
	}
	return (0);
}

int	ray_casting(t_game *game)
{
	// parsing
	int y;
	int height;
	char *map_data[] = {
		"1111111111111111111111111111111111",
		"1111111111111111111111111111111111",
		"1001000000000000000000000011111111",
		"1111111101100000111000000000000011",
		"1000000000110000000000000011111111",
		"1000000000110001111011111111111111",
		"1111011111111101110000001000111111",
		"1111011111111101010100100011111111",
		"1100000011010101110000001000111111",
		"1000000000000000110000001000111111",
		"1000000000000000110100100011111111",
		"1100000111010101111000000000111111",
		"1111011111110111011011010001111111",
		"1111111111111111111111111111111111",
		NULL
	};
	height = 0;
	while (map_data[height] != NULL)
		height++;
	game->map_height = height;
	game->map_width = ft_strlen(map_data[0]);
	game->map = malloc(sizeof(char *) * (height + 1));
	if (!game->map)
	{
		printf("Allocation failed\n");
		return (1);
	}
	y = 0;
	while (y < height)
	{
		game->map[y] = ft_strdup(map_data[y]);
		y++;
	}
	game->map[height] = NULL;
	game->tile_size = 32;
	game->direction = 'N';
	game->player.pos_x = 5.5 * 32 + 32 / 2;
	game->player.pos_y = 11.5 * 32 + 32 / 2;
	game->floor_color = 0xAA7941;
	game->ceiling_color = 0x2EC8FF;

	// raycasting
	game->win_width = game->tile_size * game->map_width;
	game->win_height = game->tile_size * game->map_height;
	init_player(game);
	init_rays(game);
	if (!init_mlx(game))
	{
		printf("Error initializing the game\n");
		return (1);
	}
	if (cast_rays(game))
		return (1);
	mlx_loop_hook(game->mlx, render_game, game);
	mlx_hook(game->win, 2, 0, key_press_hook, game);
	mlx_hook(game->win, 3, 0, key_release_hook, game);
	mlx_loop(game->mlx);
	return (0);
}

