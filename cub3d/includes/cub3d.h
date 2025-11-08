/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: mdinc <mdinc@student.42kocaeli.com.tr>     +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/03 13:03:40 by mdinc             #+#    #+#             */
/*   Updated: 2025/11/03 14:35:30 by mdinc            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H
# define CUB3D_H

# include <stdbool.h>
# include <stdlib.h>

# define WINDOW_WIDTH 1920
# define WINDOW_HEIGHT 1080
# define TILE_SIZE 64
# define MOVE_SPEED 10.0
# define ROTATION_SPEED 0.05
# define PI 3.14159265359
# define FOV 66.8496

# define KEY_W 119
# define KEY_A 97
# define KEY_S 115
# define KEY_D 100
# define KEY_UP 65362
# define KEY_DOWN 65364
# define KEY_LEFT 65361
# define KEY_RIGHT 65363
# define KEY_ESC 65307

# define NORTH 0
# define SOUTH 1
# define EAST 2
# define WEST 3

typedef struct s_mem_block
{
	void				*ptr;
	struct s_mem_block	*next;
}						t_mem_block;

typedef struct s_data
{
	void				*mlx;
	void				*win;
	void				*img;
	char				*addr;
	int					bits_per_pixel;
	int					line_length;
	int					endian;
}						t_data;

typedef struct s_texture
{
	void				*img;
	char				*addr;
	int					width;
	int					height;
	int					bits_per_pixel;
	int					line_length;
	int					endian;
}						t_texture;

typedef struct s_player
{
	double				x;
	double				y;
	double				dir_x;
	double				dir_y;
	double				plane_x;
	double				plane_y;
	double				angle;
	bool				key_up;
	bool				key_down;
	bool				key_left;
	bool				key_right;
	bool				left_rotate;
	bool				right_rotate;
}						t_player;

typedef struct s_ray
{
	double				camera_x;
	double				ray_dir_x;
	double				ray_dir_y;
	int					map_x;
	int					map_y;
	double				side_dist_x;
	double				side_dist_y;
	double				delta_dist_x;
	double				delta_dist_y;
	int					step_x;
	int					step_y;
	int					hit;
	int					side;
	double				perp_wall_dist;
	t_texture			*texture;
	int					line_height;
	int					draw_start;
	int					draw_end;
	double				wall_x;
	int					tex_x;
	double				tex_step;
	double				tex_start;
}						t_ray;

typedef struct s_map
{
	char				**grid;
	int					width;
	int					height;
	int					player_x;
	int					player_y;
	char				player_dir;
}						t_map;

typedef struct s_config
{
	char				*no_texture;
	char				*so_texture;
	char				*we_texture;
	char				*ea_texture;
	int					floor_color;
	int					ceiling_color;
	t_map				map;
}						t_config;

typedef struct s_game
{
	t_data				data;
	t_config			config;
	t_player			player;
	t_texture			textures[4];
}						t_game;

void					*ft_malloc(size_t size);
void					ft_free(void *ptr);
void					ft_mem_cleanup(void);

void					*ft_memset(void *s, int c, size_t n);
size_t					ft_strlen(const char *s);
char					*ft_strdup(const char *s1);
char					*ft_strncpy(char *dst, const char *src, size_t len);
int						ft_strcmp(const char *s1, const char *s2);
char					**ft_split(char const *s, char c);
int						ft_atoi(const char *str);

char					*get_next_line(int fd);

int						parse_config_file(t_game *game, char *filename);
int						parse_texture(t_game *game, char *line);
int						parse_color(t_game *game, char *line);
int						parse_map(t_game *game, char **lines, int start);
int						validate_map(t_game *game);

int						init_game(t_game *game);
int						init_textures(t_game *game);
int						init_player(t_game *game);

void					raycaster(t_game *game);
void					init_texture_render_data(t_game *game, t_ray *ray);
void					select_wall_texture(t_game *game, t_ray *ray);
void					compute_texture_coords(t_ray *ray);

void					perform_dda(t_game *game, t_ray *ray, int x);
void					set_ray_direction(t_ray *ray, t_player *player, int x);
void					init_steps_and_deltas(t_ray *ray, t_player *player,
							int x);

void					draw_vertical_line(t_game *game, t_ray *ray, int x);
void					draw_texture_line(t_game *game, t_ray *ray, int x,
							int y);
void					draw_pixel_on_image(t_game *game, int color, int x,
							int y);

int						is_valid_position(t_game *game, double x, double y);
int						ft_atoi_strict(const char *str);
int						ft_isspace(char c);

int						handle_keypress(int keycode, t_game *game);
int						handle_keyrelease(int keycode, t_game *game);
int						handle_close(t_game *cub3d);
void					move_forward(t_game *game);
void					move_backward(t_game *game);
void					move_left(t_game *game);
void					move_right(t_game *game);
void					rotate_left(t_game *game);
void					rotate_right(t_game *game);
void					update_player_movement(t_game *game);

void					error_exit(t_game *game, char *message);

int						is_texture_line(char *line);
int						is_map_line(char *line);
void					free_parts(char **parts);
void					free_lines(char **lines);
void					free_map_grid(t_game *game, int height);
int						find_player_position(t_game *game);

int						load_texture(t_game *game, t_texture *texture,
							char *path);
int						check_map_newline(char *content);
char					*extract_color_string(char *line, char **identifier);
int						validate_color_chars(char *str);
int						validate_comma_count(char *str);
void					init_player_direction(t_game *game);
void					init_direction_east(t_game *game);
void					init_direction_south(t_game *game);
void					init_direction_north(t_game *game);

#endif
