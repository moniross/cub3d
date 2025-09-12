/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pos_player_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 10:03:15 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/09/11 17:30:54 by mofouzi          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

void	update_pos_player(t_game *game, int i, int j, char pos)
{
	if (pos == 'N')
	{
		game->player_position = NORTH;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
		printf("player i: %d\n", i);
		printf("player j: %d\n", j);
	}
	else if (pos == 'S')
	{
		game->player_position = SOUTH;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
		printf("player i: %d\n", i);
		printf("player j: %d\n", j);
	}
	else if (pos == 'E')
	{
		game->player_position = EAST;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
		printf("player i: %d\n", i);
		printf("player j: %d\n", j);
	}
	else if (pos == 'W')
	{
		game->player_position = WEST;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
		printf("player i: %d\n", i);
		printf("player j: %d\n", j);
	}
}

void	pos_player(t_game *game)
{
	int	i;
	int	j;

	i = 0;
	while (game->map->map[i])
	{
		j = 0;
		while (game->map->map[i][j])
		{
			if (game->map->map[i][j] == 'S')
				return (update_pos_player(game, i, j, 'S'));
			if (game->map->map[i][j] == 'N')
				return (update_pos_player(game, i, j, 'N'));
			if (game->map->map[i][j] == 'W')
				return (update_pos_player(game, i, j, 'W'));
			if (game->map->map[i][j] == 'E')
				return (update_pos_player(game, i, j, 'E'));
			j++;
		}
		i++;
	}
}

int	cheek_spaces_1(t_game *game, int i, int j, int width)
{
	if (i < game->map->height_map - 1 && game->map->map[i + 1][j] && \
game->map->map[i + 1][j] != '1' && game->map->map[i + 1][j] != ' ')
		return (1);
	if (i > 0 && game->map->map[i - 1][j] \
&& game->map->map[i - 1][j] != '1' && game->map->map[i - 1][j] != ' ')
		return (1);
	if (j < width - 1 && game->map->map[i][j + 1] && \
game->map->map[i][j + 1] != '1' && game->map->map[i][j + 1] != ' ')
		return (1);
	if (j > 0 && game->map->map[i][j - 1] && game->map->map[i][j - 1] != '1' \
&& game->map->map[i][j - 1] != ' ')
		return (1);
	return (0);
}

int	cheek_spaces(t_game *game)
{
	int	i;
	int	j;
	int	width;

	i = 0;
	while (game->map->map[i])
	{
		j = 0;
		width = count_row(game->map->map[i]);
		while (game->map->map[i][j])
		{
			if (game->map->map[i][j] == ' ')
			{
				if (cheek_spaces_1(game, i, j, width) == 1)
					return (1);
			}
			j++;
		}
		i++;
	}
	return (0);
}
