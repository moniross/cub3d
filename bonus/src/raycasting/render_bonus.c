/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/23 16:58:20 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/09 12:04:47 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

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

void	draw_walls(t_game *game, int i)
{
	int				y;
	t_textures		texture;
	unsigned int	color;
	double			texture_pos;
	double			true_wall_top;

	texture = get_texture(game, i);
	texture.texture_x = get_texture_x(game, i, &texture);
	texture.y_step = (double)texture.height
		/ game->raycast.ray[i].projected_wall_height;
	true_wall_top = (WIN_HEIGHT / 2.0)
		- (game->raycast.ray[i].projected_wall_height / 2.0);
	texture_pos = (game->raycast.ray[i].wallTopPixel - true_wall_top)
		* texture.y_step;
	y = game->raycast.ray[i].wallTopPixel;
	while (y < game->raycast.ray[i].wallBottomPixel)
	{
		texture.texture_y = (int)texture_pos;
		color = get_color(&texture, texture.texture_x, texture.texture_y);
		my_mlx_pixel_put(game, i, y, color);
		texture_pos += texture.y_step;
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
	{
		mlx_cleanup(game);
		return (1);
	}
	render_ceiling_floor(game);
	i = 0;
	while (i < game->raycast.ray_num)
	{
		render_3d_walls(game, i);
		i++;
	}
	render_minimap(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img.img_ptr, 0, 0);
	return (0);
}
