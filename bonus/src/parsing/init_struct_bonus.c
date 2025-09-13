/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init_struct_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 11:22:32 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/09/09 10:31:49 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"
#include <stdlib.h>

t_game	*allocate_game(void)
{
	t_game	*game;

	game = malloc(sizeof(t_game));
	if (!game)
		return (printf("Error\n"), NULL);
	return (game);
}

int	init_textures(t_game *game)
{
	game->textures = malloc(sizeof(t_textures));
	if (!game->textures)
		return (printf("Error\n"), 1);
	game->rgb = malloc(sizeof(t_rgb));
	if (!game->textures)
		return (printf("Error\n"), 1);
	game->textures->north = NULL;
	game->textures->south = NULL;
	game->textures->west = NULL;
	game->textures->east = NULL;
	game->textures->n_north = 0;
	game->textures->n_south = 0;
	game->textures->n_west = 0;
	game->textures->n_east = 0;
	game->rgb->floor = malloc(sizeof(int) * 3);
	if (!game->rgb->floor)
		return (printf("Error\n"), 1);
	game->rgb->ceiling = malloc(sizeof(int) * 3);
	if (!game->rgb->ceiling)
	{
		free(game->rgb->floor);
		return (printf("Error\n"), 1);
	}
	return (0);
}

t_game	*init_game(void)
{
	t_game	*game;

	game = allocate_game();
	if (!game || init_textures(game))
	{
		free(game);
		return (NULL);
	}
	game->map = malloc(sizeof(t_map));
	if (!game->textures)
		return (printf("Error\n"), NULL);
	game->rgb->floor[0] = -1;
	game->rgb->floor[1] = -1;
	game->rgb->floor[2] = -1;
	game->rgb->ceiling[0] = -1;
	game->rgb->ceiling[1] = -1;
	game->rgb->ceiling[2] = -1;
	game->rgb->n_floor = 0;
	game->rgb->n_ceiling = 0;
	game->file = NULL;
	game->map->map = NULL;
	game->floor_color = -1;
	game->ceiling_color = -1;
	return (game);
}

void	mlx_cleanup(t_game *game)
{
	mlx_destroy_image(game->mlx, game->north_texture.texture_img.img_ptr);
	mlx_destroy_image(game->mlx, game->south_texture.texture_img.img_ptr);
	mlx_destroy_image(game->mlx, game->east_texture.texture_img.img_ptr);
	mlx_destroy_image(game->mlx, game->west_texture.texture_img.img_ptr);
	mlx_destroy_image(game->mlx, game->img.img_ptr);
	mlx_destroy_window(game->mlx, game->win);
}

void	free_game(t_game *game)
{
	if (game)
	{
		if (game->textures)
		{
			free(game->textures->north);
			free(game->textures->south);
			free(game->textures->west);
			free(game->textures->east);
			free(game->rgb->floor);
			free(game->rgb->ceiling);
			if (game->map->map)
				free_map(game->map->map, 0);
			free(game->textures);
		}
		if (game->raycast.ray)
			free(game->raycast.ray);
		free_map(game->file, 0);
		free(game->rgb);
		free(game->map);
		free(game);
	}
}
