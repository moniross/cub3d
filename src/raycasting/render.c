/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:58:20 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/02 17:40:56 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	render_ceiling_floor(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < WIN_HEIGHT)
	{
		x = 0;
		while (x < WIN_WIDTH)
		{
			if (y < WIN_HEIGHT / 2)
				my_mlx_pixel_put(game, x, y, game->ceiling_color);
			else
				my_mlx_pixel_put(game, x, y, game->floor_color);
			x++;
		}
		y++;
	}
}

t_textures get_texture(t_game *game, int i)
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

int	get_color(t_textures *texture, int x, int y)
{
	char				*address;
	unsigned int		color;

	// printf("x: %d y: %d\n", x, y);
	if (x < 0 || x >= texture->width || y < 0 || y >= texture->height)
		return (0x0);
	address = texture->texture_img.addr + (y * texture->texture_img.line_len + x * (texture->texture_img.bits_per_pixel / 8));
	color = *(unsigned int *)address;
	return (color);
}


void	draw_walls(t_game *game, int i)
{
	int				y;
	int				texture_x;
	int				texture_y;
	double			offset;
	t_textures		texture;
	unsigned int	color;
	double			y_step;
	double			texture_pos;
	double			true_wall_top;

	if (game->raycast.ray[i].hit_v_or_h == 1)
		offset = fmod(game->raycast.ray[i].wall_hit_x, TILE_SIZE);
	else
		offset = fmod(game->raycast.ray[i].wall_hit_y, TILE_SIZE);
	texture_x = (int)(offset * texture.width / TILE_SIZE);
	// flip
	texture = get_texture(game, i);
	y_step = (double)texture.height / game->raycast.ray[i].projected_wall_height;
	// printf("texture.height: %d\n", texture.height);
	true_wall_top = (WIN_HEIGHT / 2.0) - (game->raycast.ray[i].projected_wall_height / 2.0);
	texture_pos = (game->raycast.ray[i].wallTopPixel - true_wall_top) * y_step;  
	y = game->raycast.ray[i].wallTopPixel;
	int k = 0;
	while (y < game->raycast.ray[i].wallBottomPixel)
	{
		// printf("texture.height: %d\n", texture.height);
		// printf("texture.height: %d | projected_wall_height: %f | y_step: %f | true_wall_top: %f | wallTopPixel: %d | texture_pos: %f\n",texture.height, game->raycast.ray[i].projected_wall_height, y_step, true_wall_top, game->raycast.ray[i].wallTopPixel, texture_pos);
		texture_y = (int)texture_pos;
		color = get_color(&texture, texture_x, texture_y);
		my_mlx_pixel_put(game, i, y, color);
		texture_pos += y_step;
		// if (true_wall_top < 0)
		// 	exit(0);
		k++;
		y++;
	}
}

int	render_3d_walls(t_game *game, int i)
{
	double	correct_wall_dist;
	double	dist_to_projection;

	correct_wall_dist = game->raycast.ray[i].distance
		* cos(game->raycast.ray[i].ray_angle - game->player.rot_angle);
	if (correct_wall_dist < 0.1)
		correct_wall_dist = 0.1;
	dist_to_projection = (WIN_WIDTH / 2)
		/ tan(game->raycast.fov / 2);
	game->raycast.ray[i].projected_wall_height = ((TILE_SIZE
				/ correct_wall_dist) * dist_to_projection) * 0.5;
	game->raycast.ray[i].wallTopPixel = (WIN_HEIGHT / 2)
		- (game->raycast.ray[i].projected_wall_height / 2);
	game->raycast.ray[i].wallBottomPixel = (WIN_HEIGHT / 2)
		+ (game->raycast.ray[i].projected_wall_height / 2);
	if (game->raycast.ray[i].wallTopPixel < 0)
		game->raycast.ray[i].wallTopPixel = 0;
	if (game->raycast.ray[i].wallBottomPixel > WIN_HEIGHT)
		game->raycast.ray[i].wallBottomPixel = WIN_HEIGHT;
	draw_walls(game, i);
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
	mlx_put_image_to_window(game->mlx, game->win, game->img.img_ptr, 0, 0);
	return (0);
}
