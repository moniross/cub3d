/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   pos_player.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 10:03:15 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/09/13 14:14:00 by aelbouz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

void	update_pos_player(t_game *game, int i, int j, char pos)
{
	if (pos == 'N')
	{
		game->player_position = NORTH;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
	}
	else if (pos == 'S')
	{
		game->player_position = SOUTH;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
	}
	else if (pos == 'E')
	{
		game->player_position = EAST;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
	}
	else if (pos == 'W')
	{
		game->player_position = WEST;
		game->map->pos_x = j * TILE_SIZE + TILE_SIZE / 2;
		game->map->pos_y = i * TILE_SIZE + TILE_SIZE / 2;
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
	int	next_len;
	int	prev_len;

	if (i < game->map->height_map - 1 && game->map->map[i + 1])
	{
		next_len = count_row(game->map->map[i + 1]);
		if (j < next_len && game->map->map[i + 1][j] && \
			game->map->map[i + 1][j] != '1' && game->map->map[i + 1][j] != ' ')
			return (1);
	}
	if (i > 0 && game->map->map[i - 1])
	{
		prev_len = count_row(game->map->map[i - 1]);
		if (j < next_len && game->map->map[i - 1][j] && \
			game->map->map[i - 1][j] != '1' && game->map->map[i - 1][j] != ' ')
			return (1);
	}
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

int	coun_max_line(char	**map)
{
	int	i;
	int	max;
	int	len;

	i = 0;
	max = 0;
	len = 0;
	while (map[i])
	{
		len = count_row(map[i]);
		if (len > max)
			max = len;
		i++;
	}
	return (max);
}
