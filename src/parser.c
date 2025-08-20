/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parser.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdelhamid <abdelhamid@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/19 10:14:44 by aelbouz           #+#    #+#             */
/*   Updated: 2025/08/20 11:23:45 by abdelhamid       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

int	check_ext(char *file_path, char *ext)
{
	size_t	len;

	len = ft_strlen(file_path);
	if (len <= 4)
		return (1);
	if (ft_strncmp(file_path + len - 4, ext, 4) != 0)
		return (1);
	return (0);
}

int	lines_count(char *filename)
{
	int		count;
	int		fd;
	char	*line;

	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (printf("Error\n"), exit(1), 1);
	line = get_next_line(fd);
	count = 0;
	while (line)
	{
		count++;
		free(line);
		line = get_next_line(fd);
	}
	free (line);
	close (fd);
	return (count);
}

char	**read_file(char *filename, int i)
{
	char	**map;
	int		fd;
	char	*line;

	map = malloc(sizeof(char *) * (lines_count(filename) + 1));
	if (!map)
		return (NULL);
	fd = open(filename, O_RDONLY);
	if (fd < 0)
		return (printf("Error\n"), exit(1), NULL);
	line = get_next_line(fd);
	while (line)
	{
		map[i] = malloc(sizeof(char) * (ft_strlen(line) + 1));
		if (!map[i])
			return (free(line), free_map(map, i), close(fd), NULL);
		ft_strlcpy(map[i], line, ft_strlen(line) + 1);
		free(line);
		line = get_next_line(fd);
		i++;
	}
	map[i] = NULL;
	return (close(fd), free(line), map);
}

t_game *init_game()
{
    t_game *game = malloc(sizeof(t_game));
    if (!game)
        return (printf("Error\n"), exit(1), NULL);
    game->textures = malloc(sizeof(t_textures));
    if (!game->textures)
        return (free(game), printf("Error\n"), exit(1), NULL);
    game->textures->north = NULL;
    game->textures->south = NULL;
    game->textures->west = NULL;
    game->textures->east = NULL;
    game->file = NULL;
	game->map = NULL;
    game->floor_color = -1;
    game->ceiling_color = -1;
    return (game);
}