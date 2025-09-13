/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file_configue_bonus.c                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:23:15 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/09/13 14:18:19 by aelbouz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../../includes/cub3d_bonus.h"

char	*get_textures_path(char *line, int start)
{
	int		end;
	int		i;
	char	*path;

	while (line[start] && (line[start] == '\t' || line[start] == ' ' ))
		start++;
	end = start;
	while (line[end] && (line[end] != '\t' && line[end] != ' ' ))
		end++;
	path = malloc(sizeof(char ) * (end - start + 1));
	i = 0;
	while (line[start] && (line[start] != ' ' && \
line[start] != '\t' && line[start] != '\n'))
		path[i++] = line[start++];
	path[i] = '\0';
	while (line[start] && (line[start] == '\t' || line[start] == ' ' ))
		start++;
	if (line[start] && line[start] != '\n')
	{
		free(path);
		path = NULL;
	}
	if (path && check_ext(path, ".xpm") == 1)
		return (free(path), NULL);
	return (path);
}

void	updat_testures(int *count, char **textures, char *line, int j)
{
	if (*textures)
		free(*textures);
	*textures = get_textures_path(line, j);
	(*count)++;
}

int	file_textures(t_textures *textures, char *line, int j)
{
	while (line[j] == '\n' || line[j] == '\t' || line[j] == ' ')
		j++;
	if (line[j] == 'N' && line[j + 1] == 'O' )
		updat_testures(&(textures->n_north), &(textures->north), line, j + 2);
	else if (line[j] == 'S' && line[j + 1] == 'O')
		updat_testures(&(textures->n_south), &(textures->south), line, j + 2);
	else if (line[j] == 'W' && line[j + 1] == 'E')
		updat_testures(&(textures->n_west), &(textures->west), line, j + 2);
	else if (line[j] == 'E' && line[j + 1] == 'A')
		updat_testures(&(textures->n_east), &(textures->east), line, j + 2);
	else
		return (1);
	return (0);
}

int	check_error(t_game *game)
{
	if (game->textures->east == NULL || game->textures->west == NULL || \
		game->textures->north == NULL || game->textures->south == NULL)
		return (printf("Error\n"), 1);
	if ((game->textures->n_north != 1) || (game->textures->n_south != 1) || \
		(game->textures->n_west != 1) || (game->textures->n_east != 1))
		return (printf("Error\n"), 1);
	if (!game->rgb->ceiling || game->rgb->n_ceiling != 1)
		return (printf("Error\n"), 1);
	if (!game->rgb->floor || game->rgb->n_floor != 1)
		return (printf("Error\n"), 1);
	if (!game->map->map || is_map_valide(game) == 1)
		return (printf("Error\n"), 1);
	return (0);
}

int	parse_textures(t_game *game)
{
	int	i;

	i = 0;
	while (game->file[i])
	{
		if (file_textures(game->textures, game->file[i], 0) == 0)
			i++;
		else if (get_rgb_number(game->rgb, game->file[i], 0) == 0)
			i++;
		else if (creat_map(game, &i, 0) == 0)
			break ;
		else
			i++;
	}
	if (check_error(game))
		return (1);
	pos_player(game);
	return (0);
}
