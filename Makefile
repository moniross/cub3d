NAME = cub3D
SRC = \
	src/main.c \
	src/helper_functions/ft_strncmp.c \
	src/helper_functions/ft_strlen.c \
	src/helper_functions/get_next_line.c \
	src/helper_functions/ft_strrchr.c \
	src/helper_functions/ft_strdup.c \
	src/helper_functions/ft_strlcat.c \
	src/helper_functions/ft_strlcpy.c \
	src/helper_functions/ft_strjoin.c \
	src/helper_functions/ft_substr.c \
	src/helper_functions/ft_atoi.c \
	src/helper_functions/ft_split.c \
	src/parsing/parse_file_configue.c \
	src/parsing/parser.c \
	src/parsing/init_struct.c \
	src/parsing/parse_rgb.c \
	src/parsing/fill_map.c \
	src/parsing/check_errors.c \
	src/parsing/pos_player.c \
	src/raycasting/raycasting.c \
	src/raycasting/raycasting_utils.c \
	src/raycasting/player.c \
	src/raycasting/render.c \
	src/raycasting/h_intersection.c \
	src/raycasting/v_intersection.c \
	src/raycasting/keys_hook.c \
	src/raycasting/check_walls.c \
	src/textures/textures.c
OBJ = $(SRC:.c=.o)
HEADER = includes/cub3d.h
INC = -Iincludes

NAME_BONUS = cub3D_bonus
SRC_BONUS = \
	bonus/src/main_bonus.c \
	bonus/src/helper_functions/ft_strncmp_bonus.c \
	bonus/src/helper_functions/ft_strlen_bonus.c \
	bonus/src/helper_functions/get_next_line_bonus.c \
	bonus/src/helper_functions/ft_strrchr_bonus.c \
	bonus/src/helper_functions/ft_strdup_bonus.c \
	bonus/src/helper_functions/ft_strlcat_bonus.c \
	bonus/src/helper_functions/ft_strlcpy_bonus.c \
	bonus/src/helper_functions/ft_strjoin_bonus.c \
	bonus/src/helper_functions/ft_substr_bonus.c \
	bonus/src/helper_functions/ft_atoi_bonus.c \
	bonus/src/helper_functions/ft_split_bonus.c \
	bonus/src/parsing/parse_file_configue_bonus.c \
	bonus/src/parsing/parser_bonus.c \
	bonus/src/parsing/init_struct_bonus.c \
	bonus/src/parsing/parse_rgb_bonus.c \
	bonus/src/parsing/fill_map_bonus.c \
	bonus/src/parsing/check_errors_bonus.c \
	bonus/src/parsing/pos_player_bonus.c \
	bonus/src/raycasting/raycasting_bonus.c \
	bonus/src/raycasting/raycasting_utils_bonus.c \
	bonus/src/raycasting/player_bonus.c \
	bonus/src/raycasting/render_bonus.c \
	bonus/src/raycasting/h_intersection_bonus.c \
	bonus/src/raycasting/v_intersection_bonus.c \
	bonus/src/raycasting/keys_hook_bonus.c \
	bonus/src/raycasting/check_walls_bonus.c \
	bonus/src/textures/textures_bonus.c \
	bonus/src/minimap/minimap_bonus.c
OBJ_BONUS = $(SRC_BONUS:.c=.o)
HEADER_BONUS = bonus/includes/cub3d_bonus.h
INC_BONUS = -Ibonus/includes

FLAGS = -Wall -Wextra -Werror -g #-fsanitize=address
LFLAGS = -lmlx -framework OpenGL -framework AppKit

all: $(NAME)

bonus: $(NAME_BONUS)

$(NAME): $(OBJ)
	cc $(FLAGS) $(OBJ) $(LFLAGS) -o $(NAME)

src/%.o: src/%.c $(HEADER)
	cc $(FLAGS) $(INC) -c $< -o $@

$(NAME_BONUS): $(OBJ_BONUS)
	cc $(FLAGS) $(OBJ_BONUS) $(LFLAGS) -o $(NAME_BONUS)

bonus/src/%.o: bonus/src/%.c $(HEADER_BONUS)
	cc $(FLAGS) $(INC_BONUS) -c $< -o $@

clean:
	rm -rf $(OBJ) $(OBJ_BONUS)

fclean: clean
	rm -rf $(NAME) $(NAME_BONUS)

re: fclean all

re_bonus: fclean bonus

.PHONY: all clean fclean re bonus re_bonus
