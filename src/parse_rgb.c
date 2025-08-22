/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_rgb.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdelhamid <abdelhamid@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/22 11:51:43 by abdelhamid        #+#    #+#             */
/*   Updated: 2025/08/22 14:26:52 by abdelhamid       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/cub3d.h"

char	*get_rgb_line(char *line, int start)
{
	int		end;
	int		i;
	char	*rgb_line;

	while (line[start] && (line[start] == '\t' || line[start] == ' ' ))
		start++;
	end = start;
	while (line[end] && (line[end] != '\t' && line[end] != ' ' ))
		end++;
	rgb_line = malloc(sizeof(char ) * (end - start + 1));
	i = 0;
	while (line[start] && (line[start] != ' ' && \
line[start] != '\t' && line[start] != '\n'))
		rgb_line[i++] = line[start++];
	rgb_line[i] = '\0';
	while (line[start] && (line[start] == '\t' || line[start] == ' ' ))
		start++;
	if (line[start] && line[start] != '\n')
	{
		free(line);
		free(rgb_line);
		return (printf("Error\n"), exit(1), NULL);
	}
	return (rgb_line);
}

int	count_commas(const char *str)
{
	int	i;
	int	count;

	count = 0;
	i = 0;
	while (str[i])
	{
		if (str[i] == ',')
			count++;
		i++;
	}
	return (count);
}

int	*convert_rgb(char	*line)
{
	int		*rgb;
	int		i;
	char	**split;
	int		count;
	int		nb;

	rgb = malloc(sizeof(int) * 3);
	split = ft_split(line, ',');
	i = 0;
	count = 0;
	while (split[i++])
		count++;
	if (count != 3 || count_commas(line) != 2)
		return (free(rgb), free_map(split, 0), \
printf("Error\n"), exit(1), NULL);
	i = 0;
	while (split[i])
	{
		nb = ft_atoi(split[i]);
		if (nb < 0 || nb > 255)
			return (printf("Error\n"), exit(1), NULL);
		rgb[i] = nb;
		i++;
	}
	return (free_map(split, 0), rgb);
}

int	get_rgb_number(t_textures *textures, char *line, int j)
{
	char	*rgb_line;

	while (line[j] == '\n' || line[j] == '\t' || line[j] == ' ')
		j++;
	if (line[j] == 'C')
	{
		rgb_line = get_rgb_line(line, j + 1);
		if (textures->ceiling)
			free(textures->ceiling);
		textures->ceiling = convert_rgb(rgb_line);
		textures->n_ceiling++;
		free(rgb_line);
	}
	else if (line[j] == 'F')
	{
		rgb_line = get_rgb_line(line, j + 1);
		if (textures->floor)
			free(textures->floor);
		textures->floor = convert_rgb(rgb_line);
		textures->n_floor++;
		free(rgb_line);
	}
	else
		return (1);
	return (0);
}
