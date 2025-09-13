/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_map.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/24 13:05:41 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/09/13 11:22:06 by aelbouz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d.h"

int	count_row(char *line)
{
	int	j;
	int	k;

	j = 0;
	k = 0;
	while (line[j])
	{
		while (line[j] && (line[j] == '\t' || line[j] == '\n'))
			j++;
		if (!line[j])
			break ;
		if (line[j] && (line[j] == 'E' || line[j] == 'N' || line[j] == 'S' || \
line[j] == 'W' || line[j] == '1' || line[j] == '0' || line[j] == ' '))
		{
			k++;
			j++;
		}
		else
			break ;
	}
	return (k);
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

char	*fill_lines_map(char *line, int width)
{
	int		j;
	int		i;
	char	*map;

	i = 0;
	j = 0;
	map = malloc(sizeof(char) * (width + 1));
	if (!map)
		return (NULL);
	while (line[i] && (line[i] == '\t' || line[i] == '\n' || line[i] == ' '))
		i++;
	while (line[i] && (line[i] == 'E' || line[i] == 'N' || line[i] == 'S' || \
line[i] == 'W' || line[i] == '1' || line[i] == '0' || line[i] == ' '))
		map[j++] = line[i++];
	if (j < width)
	{
		map[j] = ' ';
		j++;
	}
	map[j] = '\0';
	return (map);
}

int	fill_all_map(t_game *game, int *i)
{
	int	j;

	j = 0;
	while (j < game->map->height_map && game->file[*i])
	{
		game->map->map[j] = fill_lines_map(game->file[*i], game->map->width);
		if (!game->map->map[j])
		{
			free_map(game->map->map, 0);
			game->map->map = NULL;
			return (1);
		}
		j++;
		(*i)++;
	}
	game->map->map[j] = NULL;
	return (0);
}

int	count_lines(t_game *game, int i, int j)
{
	int	count;

	count = 0;
	while (game->file[i])
	{
		j = 0;
		while (game->file[i][j] == ' ' || game->file[i][j] == '\t' || \
game->file[i][j] == '\n')
			j++;
		if (game->file[i][j] != '1' && game->file[i][j] != '0' && \
game->file[i][j] != 'W' && game->file[i][j] != 'E' && \
game->file[i][j] != 'S' && game->file[i][j] != 'N' && game->file[i][j] != ' ')
			break ;
		count++;
		i++;
	}
	game->map->index_end_map = i;
	return (count);
}

int	creat_map(t_game *game, int *i, int j)
{
	game->map->height_map = count_lines(game, *i, j);
	game->map->width = coun_max_line(game->file);
	if (game->map->height_map == 0)
		return (1);
	game->map->map = malloc(sizeof(char *) * (game->map->height_map + 1));
	if (!game->map->map)
		return (1);
	if (fill_all_map(game, i))
	{
		free(game->map->map);
		game->map->map = NULL;
		return (1);
	}
	return (0);
}
