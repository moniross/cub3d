/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 16:39:54 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/13 12:08:05 by aelbouz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	free_map(char **map, int j)
{
	while (map[j])
	{
		free(map[j]);
		j++;
	}
	free (map);
}

void	print_file_data(t_game *game)
{
	int	k;

	printf("textures east: %s\ntextures west: %s\ntextures north: \
%s\ntextures south: %s\n", game->textures->east, game->textures->west, \
game->textures->north, game->textures->south);
	if (game->rgb->ceiling)
		printf("ceiling color: %d %d %d\n", game->rgb->ceiling[0], \
game->rgb->ceiling[1], game->rgb->ceiling[2]);
	if (game->rgb->floor)
		printf("floor color: %d %d %d\n", game->rgb->floor[0], \
game->rgb->floor[1], game->rgb->floor[2]);
	k = 0;
	printf("map:\n");
	while (game->map->map[k])
	{
		printf("|%s|\n", game->map->map[k]);
		k++;
	}
	if (game->player_position == NORTH)
		printf("player position is NORTH\n");
	if (game->player_position == SOUTH)
		printf("player position is SOUTH\n");
	if (game->player_position == EAST)
		printf("player position is EAST\n");
	if (game->player_position == WEST)
		printf("player position is WEST\n");
}

void	f(void)
{
	system("leaks cub3D");
}

int	main(int ac, char **av)
{
	t_game	*game;

	atexit(f);
	if (ac != 2 || check_ext(av[1], ".cub") == 1)
		return (printf("Error\n"), exit(1), 1);
	game = init_game();
	if (!game)
		return (printf("Error\n"), exit(1), 1);
	game->file = read_file(av[1], 0);
	if (!game->file)
		return (free_game(game), printf("Error\n"), exit(1), 1);
	if (parse_textures(game) == 1)
		return (free_game(game), exit(1), 1);
	print_file_data(game);
	ray_casting(game);
	free_game(game);
	if (game->raycast.ray)
		free(game->raycast.ray);
	free(game);
	return (0);
}
