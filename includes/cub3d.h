/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: abdelhamid <abdelhamid@student.42.fr>      +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 16:54:55 by mofouzi           #+#    #+#             */
/*   Updated: 2025/08/26 10:42:33 by abdelhamid       ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include <limits.h>
# include <mlx.h>
# include <fcntl.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

typedef struct s_textures
{
	char			*north;
	char			*south;
	char			*west;
	char			*east;
	int				n_north;
	int				n_south;
	int				n_west;
	int				n_east;
}	t_textures;

typedef struct s_rgb
{
	int				*floor;
	int				*ceiling;
	int				n_floor;
	int				n_ceiling;
}	t_rgb;

typedef struct s_map
{
	char			**map;
	int				height_map;
	int				index_end_map;
	int				pos_x;
	int				pos_y;
}	t_map;

typedef enum e_player_position
{
	NORTH,
	SOUTH,
	WEST,
	EAST
}	t_player_position;

typedef struct s_game
{
	t_rgb				*rgb;
	t_textures			*textures;
	t_map				*map;
	t_player_position	player_position;
	char				**file;
	int					floor_color;
	int					ceiling_color;
}	t_game;

int		ft_strncmp(const char *s1, const char *s2, size_t n);
size_t	ft_strlen(const char *s);
int		map_valid(char **map);
char	*get_next_line(int fd);
void	free_map(char **map, int j);
size_t	ft_strlcpy(char *dst, const char *src, size_t dstsize);
char	*ft_strrchr(const char *s, int c);
char	*ft_strdup(const char *s1);
size_t	ft_strlcat(char *dst, const char *src, size_t dstsize);
char	*ft_strjoin(char const *s1, char const *s2);
int		check_ext(char *file_path, char *ext);
t_game	*init_game(void);
char	**read_file(char *filename, int i);
char	*ft_substr(char const *s, unsigned int start, size_t len);
int		parse_textures(t_game *game);
char	**ft_split(char const *s, char c);
int		ft_atoi(const char *str);
void	free_map(char **map, int j);
void	free_game(t_game *game);
int		get_rgb_number(t_rgb *rgb, char *line, int j);
int		creat_map(t_game *game, int *i, int j);
int		count_row(char *line);
int		is_map_valide(t_game *game);
void	pos_player(t_game *game);
int		cheek_spaces(t_game *game);
#endif
