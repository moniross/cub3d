/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 16:29:02 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/28 16:33:44 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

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

int	calcul_width(t_game *game)
{
	int	y;
	int count[game->map->height_map];
	int	width;

	width = ft_strlen(game->map->map[0]);
	y = 1;
	while (y < game->map->height_map)
	{
		count[y] = ft_strlen(game->map->map[y]);
		if (count[y] > width)
			width = count[y];
		y++;
	}
	return (width);
}

int	calcul_width_at(t_game *game, int y)
{
	return (ft_strlen(game->map->map[y]));
}

int	convert_to_rgb(int r, int g, int b)
{
	return (r << 16 | g << 8 | b << 0);
}

int	ray_casting(t_game *game)
{
	game->floor_color = convert_to_rgb(game->rgb->floor[0], game->rgb->floor[1], game->rgb->floor[2]);
	game->ceiling_color = convert_to_rgb(game->rgb->ceiling[0], game->rgb->ceiling[1], game->rgb->ceiling[2]);
	game->map->width_map = calcul_width(game);
	printf("width: %d\n", game->map->width_map);
	printf("height: %d\n", game->map->height_map);
	game->win_width = TILE_SIZE * game->map->width_map;
	game->win_height = TILE_SIZE * game->map->height_map;
	printf("WINDOW: %dx%d\n",game->win_width, game->win_height);
	init_player(game);
	printf("x=%d y=%d\n", game->player.dir_x, game->player.dir_y);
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
	mlx_hook(game->win, 17, 0, close_window, game);
	mlx_loop(game->mlx);
	return (0);
}
