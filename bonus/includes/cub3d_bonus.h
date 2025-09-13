/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aelbouz <aelbouz@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/08/18 16:54:55 by mofouzi           #+#    #+#             */
/*   Updated: 2025/09/13 14:17:54 by aelbouz          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include <limits.h>
# include <mlx.h>
# include <fcntl.h>
# include <math.h>

# ifndef BUFFER_SIZE
#  define BUFFER_SIZE 42
# endif

# define TILE_SIZE 32
# define WIN_WIDTH 1088
# define WIN_HEIGHT 512

typedef struct s_player
{
	double	pos_x;
	double	pos_y;
	int		turn_dir;
	int		walk_dir;
	int		move_left_right;
	double	rot_angle;
	double	move_speed;
	double	rot_speed;
}	t_player;

typedef struct s_img
{
	void	*img_ptr;
	char	*addr;
	int		bits_per_pixel;
	int		line_len;
	int		endian;
}	t_img;

typedef struct s_ray
{
	double	ray_angle;
	double	x_step;
	double	y_step;
	double	point_x;
	double	point_y;
	double	next_x;
	double	next_y;
	double	h_wallhit_x;
	double	h_wallhit_y;
	double	v_wallhit_x;
	double	v_wallhit_y;
	double	hor_dist;
	double	ver_dist;
	double	distance;
	int		hit_v_or_h;
	double	wall_hit_x;
	double	wall_hit_y;
	int		ray_down;
	int		ray_right;
	double	projected_wall_height;
	int		walltoppixel;
	int		wallbottompixel;
}	t_ray;

typedef struct s_raycast
{
	double	fov;
	int		ray_num;
	t_ray	*ray;
}	t_raycast;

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
	int				width;
	int				height;
	t_img			texture_img;
	int				texture_x;
	int				texture_y;
	double			y_step;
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
	int				width;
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
	void				*mlx;
	void				*win;
	t_img				img;
	t_player			player;
	t_raycast			raycast;
	t_textures			north_texture;
	t_textures			south_texture;
	t_textures			east_texture;
	t_textures			west_texture;
}	t_game;

int			ft_strncmp(const char *s1, const char *s2, size_t n);
size_t		ft_strlen(const char *s);
int			map_valid(char **map);
char		*get_next_line(int fd);
void		free_map(char **map, int j);
size_t		ft_strlcpy(char *dst, const char *src, size_t dstsize);
char		*ft_strrchr(const char *s, int c);
char		*ft_strdup(const char *s1);
size_t		ft_strlcat(char *dst, const char *src, size_t dstsize);
char		*ft_strjoin(char const *s1, char const *s2);
int			check_ext(char *file_path, char *ext);
t_game		*init_game(void);
char		**read_file(char *filename, int i);
char		*ft_substr(char const *s, unsigned int start, size_t len);
int			parse_textures(t_game *game);
char		**ft_split(char const *s, char c);
int			ft_atoi(const char *str);
void		free_map(char **map, int j);
void		free_game(t_game *game);
int			get_rgb_number(t_rgb *rgb, char *line, int j);
int			creat_map(t_game *game, int *i, int j);
int			count_row(char *line);
int			is_map_valide(t_game *game);
void		pos_player(t_game *game);
int			cheek_spaces(t_game *game);
int			coun_max_line(char	**map);
// raycasting
int			ray_casting(t_game *game);
void		init_player(t_game *game);
void		init_rays(t_game *game);
int			init_mlx(t_game *game);
void		update_player(t_game *game);
int			key_press_hook(int keycode, t_game *game);
int			key_release_hook(int keycode, t_game *game);
int			render_game(t_game *game);
int			cast_rays(t_game *game);
int			h_intersection(t_game *game, int i);
int			v_intersection(t_game *game, int i);
double		points_distance(double x1, double y1, double x2, double y2);
int			has_wall_at(t_game *game, double x, double y);
int			close_window(t_game *game);
int			is_not_wall(t_game *game, long x, long y);
void		mlx_cleanup(t_game *game);

// textures
int			load_all_textures(t_game *game);
void		draw_walls(t_game *game, int i);
t_textures	get_texture(t_game *game, int i);
int			get_texture_x(t_game *game, int i, t_textures *texture);
int			get_color(t_textures *texture, int x, int y);
void		my_mlx_pixel_put(t_game *game, int x, int y, int color);
int			coun_max_line(char	**map);

// minimap
void		render_minimap(t_game *game);
#endif
