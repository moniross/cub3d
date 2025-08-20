/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdelhamid <abdelhamid@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 16:39:54 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/20 11:20:21 by abdelhamid       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

void	free_map(char **map, int j)
{
	while (map[j])
	{
		free(map[j++]);
	}
	free (map);
}

int	main(int ac, char **av)
{
	t_game *game;
	if (ac != 2 || check_ext(av[1], ".cub") == 1)
		return (printf("Error\n"), exit(1), 1);
	game = init_game();
	if (!game)
        return (printf("Error\n"), exit(1), 1);
	game->file = read_file(av[1], 0);
	if (!game->file)
        return (printf("Error\n"), exit(1), 1);
	parse_textures(game);
	return (0);
}
