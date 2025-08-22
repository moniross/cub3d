/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdelhamid <abdelhamid@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 16:39:54 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/22 15:29:44 by abdelhamid       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	free_map(char **map, int j)
{
	while (map[j])
		free(map[j++]);
	free (map);
}

int	main(int ac, char **av)
{
	t_game	*game;

	if (ac != 2 || check_ext(av[1], ".cub") == 1)
		return (printf("Error \n"), exit(1), 1);
	game = init_game();
	if (!game)
		return (printf("Error\n"), exit(1), 1);
	game->file = read_file(av[1], 0);
	if (!game->file)
		return (free_game(game), printf("Error\n"), exit(1), 1);
	if (parse_textures(game) == 1)
		return (free_game(game), exit(1), 1);
	printf("%s\n%s\n%s\n%s\n", game->textures->east, game->textures->west, \
game->textures->north, game->textures->south);
	if (game->textures->ceiling)
		printf("%d %d %d\n", game->textures->ceiling[0], \
game->textures->ceiling[1], game->textures->ceiling[2]);
	if (game->textures->floor)
		printf("%d %d %d\n", game->textures->floor[0], \
game->textures->floor[1], game->textures->floor[2]);
	free_game(game);
	return (0);
}
