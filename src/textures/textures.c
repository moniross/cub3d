/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/09/03 11:50:48 by mofouzi           #+#    #+#             */
<<<<<<< HEAD
/*   Updated: 2025/09/13 08:41:51 by aelbouz          ###   ########.fr       */
=======
/*   Updated: 2025/09/13 11:46:37 by mofouzi          ###   ########.fr       */
>>>>>>> b65e9a2e5bba742ce93c1032656a18aaea5f4c62
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	load_texture(void *mlx, char *path, t_textures *texture)
{
	texture->texture_img.img_ptr = mlx_xpm_file_to_image(mlx, path,
			&texture->width, &texture->height);
	if (!texture->texture_img.img_ptr)
	{
		printf("Error\n");
		return (0);
	}
	texture->texture_img.addr = mlx_get_data_addr(texture->texture_img.img_ptr,
			&texture->texture_img.bits_per_pixel,
			&texture->texture_img.line_len,
			&texture->texture_img.endian);
	if (!texture->texture_img.addr)
	{
		mlx_destroy_image(mlx, texture->texture_img.img_ptr);
		printf("Error\n");
		return (0);
	}
	return (1);
}

int	load_all_textures(t_game *game)
{
	if (!load_texture(game->mlx, game->textures->north, &game->north_texture))
		return (0);
	if (!load_texture(game->mlx, game->textures->south, &game->south_texture))
	{
		mlx_destroy_image(game->mlx, game->north_texture.texture_img.img_ptr);
		return (0);
	}
	if (!load_texture(game->mlx, game->textures->east, &game->east_texture))
	{
		mlx_destroy_image(game->mlx, game->north_texture.texture_img.img_ptr);
		mlx_destroy_image(game->mlx, game->south_texture.texture_img.img_ptr);
		return (0);
	}
	if (!load_texture(game->mlx, game->textures->west, &game->west_texture))
	{
		mlx_destroy_image(game->mlx, game->north_texture.texture_img.img_ptr);
		mlx_destroy_image(game->mlx, game->south_texture.texture_img.img_ptr);
		mlx_destroy_image(game->mlx, game->east_texture.texture_img.img_ptr);
		return (0);
	}
	return (1);
}

t_textures	get_texture(t_game *game, int i)
{
	if (game->raycast.ray[i].hit_v_or_h == 1)
	{
		if (game->raycast.ray[i].ray_down)
			return (game->north_texture);
		else
			return (game->south_texture);
	}
	else
	{
		if (game->raycast.ray[i].ray_right)
			return (game->west_texture);
		else
			return (game->east_texture);
	}
}

int	get_texture_x(t_game *game, int i, t_textures *texture)
{
	int			texture_x;
	double		offset;

	if (game->raycast.ray[i].hit_v_or_h == 1)
		offset = fmod(game->raycast.ray[i].wall_hit_x, TILE_SIZE);
	else
		offset = fmod(game->raycast.ray[i].wall_hit_y, TILE_SIZE);
	texture_x = (int)(offset * texture->width / TILE_SIZE);
	return (texture_x);
}

int	get_color(t_textures *texture, int x, int y)
{
	char				*address;
	unsigned int		color;

	if (x < 0 || x >= texture->width || y < 0 || y >= texture->height)
		return (0x0);
	address = texture->texture_img.addr + (y * texture->texture_img.line_len
			+ x * (texture->texture_img.bits_per_pixel / 8));
	color = *(unsigned int *)address;
	return (color);
}
