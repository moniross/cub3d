NAME = cub3D
SRC = src/main.c
OBJ = $(SRC:.c=.o)
HEADER = includes/cub3d.h
LDFLAGS = -lmlx -framework OpenGL -framework AppKit
LIBFT_DIR = libft
LIBFT = $(LIBFT_DIR)/libft.a
LIBFT_HEADER = $(LIBFT_DIR)/libft.h

all: $(NAME)

$(NAME): $(OBJ) $(MLX_LIB) $(LIBFT)
	cc $(CFLAGS) $(OBJ) $(LIBFT) $(LDFLAGS) -o $(NAME)

$(LIBFT): libft
	@make -C $(LIBFT_DIR)

%.o: %.c $(HEADER) $(LIBFT) $(LIBFT_HEADER)
	cc $(CFLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)
	@make -C $(LIBFT_DIR) clean

fclean: clean
	rm -rf $(NAME)
	@make -C $(LIBFT_DIR) fclean

re: fclean all

.PHONY: all clean fclean re libft
