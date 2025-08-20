NAME = cub3D
SRC = src/main.c src/ft_strncmp.c src/ft_strlen.c src/parser.c src/get_next_line.c src/ft_strrchr.c \
src/ft_strdup.c src/ft_strlcat.c  src/ft_strlcpy.c src/ft_strjoin.c src/ft_substr.c src/parse_file_configue.c
OBJ = $(SRC:.c=.o)
HEADER = includes/cub3d.h
FLAGS = -Wall -Wextra -Werror -g

all: $(NAME)

$(NAME): $(OBJ)
	cc $(FLAGS) $(OBJ) -o $(NAME)

%.o: %.c $(HEADER)
	cc $(FLAGS) -c $< -o $@

clean:
	rm -rf $(OBJ)

fclean: clean
	rm -rf $(NAME)

re: fclean all

.PHONY: all clean fclean re
