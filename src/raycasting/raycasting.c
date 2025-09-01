/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/21 16:29:02 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/01 18:15:38 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	cast_ray(t_game *game, int i)
{
	h_intersection(game, i);
	v_intersection(game, i);
	game->raycast.ray[i].hit_v_or_h = 0;
	if (game->raycast.ray[i].hor_dist < game->raycast.ray[i].ver_dist)
	{
		game->raycast.ray[i].wall_hit_x = game->raycast.ray[i].h_wallhit_x;
		game->raycast.ray[i].wall_hit_y = game->raycast.ray[i].h_wallhit_y;
		game->raycast.ray[i].distance = game->raycast.ray[i].hor_dist;
		game->raycast.ray[i].hit_v_or_h = 1;
	}
	else
	{
		game->raycast.ray[i].wall_hit_x = game->raycast.ray[i].v_wallhit_x;
		game->raycast.ray[i].wall_hit_y = game->raycast.ray[i].v_wallhit_y;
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
		game->raycast.ray[i].ray_angle = game->player.rot_angle
			- (game->raycast.fov / 2)
			+ i * (game->raycast.fov / game->raycast.ray_num);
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

int	convert_to_rgb(int r, int g, int b)
{
	return (r << 16 | g << 8 | b << 0);
}

int	load_texture(void *mlx, char *path, t_textures *texture)
{
	// printf("path: %s\n", path);
	texture->texture_img.img_ptr = mlx_xpm_file_to_image(mlx, path,
		&texture->width, &texture->height);
	if (!texture->texture_img.img_ptr)
	{
		printf("Error: Failed to load texture file: %s\n", path);
		return (0);
	}
	texture->texture_img.addr = mlx_get_data_addr(texture->texture_img.img_ptr,
		&texture->texture_img.bits_per_pixel, &texture->texture_img.line_len,
		&texture->texture_img.endian);
	if (!texture->texture_img.addr)
	{
		printf("Error: Failed to get img address of: %s\n", path);
		return (0);
	}
	return (1);
}

int	load_all_textures(t_game *game)
{
	if (!load_texture(game->mlx, game->textures->north, &game->north_texture))
		return (0);
	if (!load_texture(game->mlx, game->textures->south, &game->south_texture))
		return (0);
	if (!load_texture(game->mlx, game->textures->east, &game->east_texture))
		return (0);
	if (!load_texture(game->mlx, game->textures->west, &game->west_texture))
		return (0);
	return (1);
}

int	ray_casting(t_game *game)
{
	game->floor_color = convert_to_rgb(game->rgb->floor[0],
			game->rgb->floor[1], game->rgb->floor[2]);
	game->ceiling_color = convert_to_rgb(game->rgb->ceiling[0],
			game->rgb->ceiling[1], game->rgb->ceiling[2]);
	init_player(game);
	init_rays(game);
	if (!init_mlx(game))
	{
		printf("Error: initializing the game\n");
		return (1);
	}
	if (!load_all_textures(game))
	{
		mlx_destroy_image(game->mlx, game->img.img_ptr);
		mlx_destroy_window(game->mlx, game->win);
		return (1);
	}
	if (cast_rays(game))
	{
		mlx_cleanup(game);
		return (1);
	}
	mlx_loop_hook(game->mlx, render_game, game);
	mlx_hook(game->win, 2, 0, key_press_hook, game);
	mlx_hook(game->win, 3, 0, key_release_hook, game);
	mlx_hook(game->win, 17, 0, close_window, game);
	mlx_loop(game->mlx);
	return (0);
}
