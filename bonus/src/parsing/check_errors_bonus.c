/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_errors_bonus.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/26 10:00:58 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/09/13 14:16:25 by aelbouz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

int	cheek_elem(char **map)
{
	int	i;
	int	j;
	int	player_count;

	player_count = 0;
	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] != '0' && map[i][j] != '1' \
				&& map[i][j] != 'E' && map[i][j] != 'N' \
				&& map[i][j] != 'S' && map[i][j] != 'W' && map[i][j] != ' ')
				return (1);
			else if (map[i][j] == 'E' || map[i][j] == 'N' \
				|| map[i][j] == 'S' || map[i][j] == 'W')
				player_count++;
			j++;
		}
		i++;
	}
	if (player_count != 1)
		return (1);
	return (0);
}

int	check_top_or_bottom(char **map, int lines)
{
	int	i;

	i = 0;
	while (map[0][i])
	{
		if (map[0][i] != ' ' && map[0][i] != '1')
			return (1);
		i++;
	}
	i = 0;
	while (map[lines - 1][i])
	{
		if (map[lines - 1][i] != '1' && map[lines - 1][i] != ' ')
			return (1);
		i++;
	}
	return (0);
}

int	cheek_walls(char **map, int lines)
{
	int	i;
	int	row;

	i = 0;
	while (map[i])
	{
		row = count_row(map[i]);
		if ((map[i][0] != '1' && map[i][0] != ' ') || \
			(map[i][row - 1] != '1' && map[i][row - 1] != ' '))
			return (1);
		i++;
	}
	if (check_top_or_bottom(map, lines) == 1)
		return (1);
	return (0);
}

int	is_map_at_end(t_game *game)
{
	int	i;
	int	j;

	i = game->map->index_end_map;
	while (game->file[i])
	{
		j = 0;
		while (game->file[i][j])
		{
			if (game->file[i][j] != ' ' && game->file[i][j] != '\t' && \
				game->file[i][j] != '\n')
				return (1);
			j++;
		}
		i++;
	}
	return (0);
}

int	is_map_valide(t_game *game)
{
	if (cheek_walls(game->map->map, game->map->height_map))
		return (1);
	if (cheek_elem(game->map->map) == 1)
		return (1);
	if (is_map_at_end(game) == 1)
		return (1);
	if (cheek_spaces(game) == 1)
		return (1);
	return (0);
}
