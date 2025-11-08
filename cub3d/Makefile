NAME = cub3D

CC = gcc
CFLAGS = -Wall -Wextra -Werror -g
MLX_FLAGS = -Lminilibx-linux -lmlx -lXext -lX11 -lm

SRCS = src/main.c \
 	   src/move_wasd.c \
	   src/garbage_collector.c \
	   src/raycasting.c \
	   src/raycasting_dda.c \
	   src/raycasting_draw.c \
	   src/movement.c \
	   src/is_valid_position.c \
	   parser/parse_config.c \
	   parser/parse_texture.c \
	   parser/parse_color.c \
	   parser/parse_map.c \
	   parser/validate_map.c \
	   initialize/init_cub3d.c \
	   initialize/init_player.c \
	   initialize/init.c \
	   LIBFT/get_next_line.c \
	   LIBFT/ft_memset.c \
	   LIBFT/ft_strlen.c \
	   LIBFT/ft_strdup.c \
	   LIBFT/ft_strncpy.c \
	   LIBFT/ft_strcmp.c \
	   LIBFT/ft_split.c \
	   LIBFT/ft_atoi.c \
	   LIBFT/ft_string_utils.c \
	   parser/find_player.c \
	   parser/free.c \
	   parser/newline.c \
	   parser/parse_utils.c



OBJS = $(SRCS:.c=.o)

INCLUDES = -I includes -I minilibx-linux

all: $(NAME)

$(NAME): $(OBJS)
	$(CC) $(CFLAGS) $(OBJS) $(MLX_FLAGS) -o $(NAME)

%.o: %.c
	$(CC) $(CFLAGS) $(INCLUDES) -c $< -o $@

clean:
	rm -f $(OBJS)

fclean: clean
	rm -f $(NAME)

re: fclean all

.PHONY: all clean fclean re
