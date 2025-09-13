/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mofouzi <mofouzi@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 16:39:54 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/13 14:52:34 by mofouzi          ###   ########.fr       */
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

int	main(int ac, char **av)
{
	t_game	*game;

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
	ray_casting(game);
	free_game(game);
	if (game->raycast.ray)
		free(game->raycast.ray);
	free(game);
	return (0);
}
