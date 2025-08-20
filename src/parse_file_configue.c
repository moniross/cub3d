/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_file_configue.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdelhamid <abdelhamid@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/20 09:23:15 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/08/20 11:29:02 by abdelhamid       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"


char *get_textures_path(char *line, int start)
{
	int end;
	int i;
	char *path;

	while (line[start] && (line[start] == '\t' || line[start] == ' ' ))
		start++;
	end = start;
	while (line[end] && (line[end] != '\t' && line[end] != ' ' ))
		end++;
	path = malloc(sizeof(char ) * (end - start + 1));
	i = 0;
	while (line[start] && (line[start] != ' ' && line[start] != '\t' && line[start] != '\n'))
		path[i++] = line[start++];
	path[i] = '\0';
	while (line[start] && (line[start] == '\t' || line[start] == ' ' ))
		start++;
	if (line[start] && line[start] != '\n')
	{
		free(line);
		path = NULL;
	}
	if (check_ext(path, ".xpm") == 1)
		return ( printf("Error\n"), printf("%s", path), exit(1), NULL);
	return (path);
}

int	file_textures(t_textures *textures, char **file, int i, int j)
{
	while (file[i][j] == '\n' || file[i][j] == '\t' || file[i][j] == ' ')
		j++;
	if (file[i][j] == 'N' && file[i][j + 1] == 'O' && !(textures->north))
		textures->north = get_textures_path(file[i], j + 2);
	else if (file[i][j] == 'S' && file[i][j + 1] == 'O' && !(textures->south))
		textures->south = get_textures_path(file[i], j + 2);
	else if (file[i][j] == 'W' && file[i][j + 1] == 'E' && !(textures->west))
		textures->west = get_textures_path(file[i], j + 2);
	else if (file[i][j] == 'E' && file[i][j + 1] == 'A' && !(textures->east))
		textures->east = get_textures_path(file[i], j + 2);
	else
	 	return (1);
	return (0);
}

int	parse_textures(t_game *game)
{
	int	i;
	
	i = 0;
	while (game->file[i])
	{
		if (file_textures(game->textures, game->file, i, 0) == 0)
			i++;
		
	}
	return (0);
}
