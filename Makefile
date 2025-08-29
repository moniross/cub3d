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
	src/parsing_textures/parse_file_configue.c \
	src/parsing_textures/parser.c \
	src/parsing_textures/init_struct.c \
	src/parsing_textures/parse_rgb.c \
	src/parsing_textures/fill_map.c \
	src/parsing_textures/check_errors.c \
	src/parsing_textures/pos_player.c \
	src/raycasting/raycasting.c \
	src/raycasting/raycasting_utils.c \
	src/raycasting/player.c \
	src/raycasting/render.c \
	src/raycasting/h_intersection.c \
	src/raycasting/v_intersection.c \
	src/raycasting/keys_hook.c \
	src/raycasting/check_walls.c
OBJ = $(SRC:.c=.o)
HEADER = includes/cub3d.h
FLAGS = -Wall -Wextra -Werror -g -fsanitize=address
LFLAGS = -lmlx -framework OpenGL -framework AppKit

all: $(NAME)

$(NAME): $(OBJ)
	cc $(FLAGS) $(OBJ) $(LFLAGS) -o $(NAME)

%.o: %.c $(HEADER)
	cc $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
