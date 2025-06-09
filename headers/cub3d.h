/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/21 17:23:55 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 16:27:03 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_H

# define CUB3D_H

# include <stdio.h>
# include <stdlib.h>
# include <fcntl.h>
# include <unistd.h>
# include <math.h>
# include "../libft/libft.h"
# include "../minilibx-linux/mlx.h"
# include <stdbool.h>

# define ESC 65307

# define MAIS 65363
# define MENUS 65361
# define ESQUERDA 97
# define CIMA 119
# define DIREITA 100
# define BAIXO 115
# define MOVE_SPEED 4.0
# define WIDTH 1920 / 2
# define HEIGHT 1080 / 2
# define DEBUG_MODE 1

/*  30 = A
31 = S
32 = D
17 = W */
typedef struct s_map
{
	char	**map;
	int		width;
	int		height;
	int		player_x;
	int		player_y;
	char	orientation;
	int		tile_size;
}	t_map;

typedef struct s_player
{
	double		x;
	double		y;
	double	angle;
	double	dir_x;
	double	dir_y;
	double	plane_x;
	double	plane_y;
	double	map_x;
	double	map_y;
	double	wall_x;
	bool	key_up;
	bool	key_down;
	bool	key_left;
	bool	key_right;
	bool	left_rotate;
	bool	right_rotate;
	int		side;
	int		prev_x;
}	t_player;

typedef struct s_data
{
	char	*north;
	char	*south;
	char	*west;
	char	*east;
	int		floor_color[3];
	int		ceiling_color[3];
	int		fd;
}	t_data;

typedef struct mlx
{
	void	*mlx;
	void	*win;
	void	*img;
	char	*addr;
	int		bits_per_pixel;
	int		line_length;
	int		endian;
}	t_mlx;

typedef struct s_img
{
    void	*img;
    char	*addr;
    int		bits_per_pixel;
    int		line_length;
    int		endian;
    int		width;
    int		height;
} t_img;

typedef struct s_cub
{
	t_map	map;
	t_data	data;
	t_player	player;
	t_mlx	mlx;
	char	*line;
	t_img	img_north;
	t_img	img_south;
	t_img	img_west;
	t_img	img_east;
}	t_cub;

typedef struct s_hit {
	double x;         // Coordenada X do ponto de colisão
	double y;         // Coordenada Y do ponto de colisão
	double distance;  // Distância do jogador até o ponto de colisão
	int found;        // Flag indicando se a colisão foi encontrada
} t_hit;


t_cub	*init_cub(void);

void	free_split(char **split);
void	verfiy(int ac, char **av);
void	verify_path_map(char **av);
void	verify_path_textura(char *av, char *line);
int		vetor_length(char **vet);
void	verfiy_interior(char **av);
int		on_file(char *filename);
char	*get_next_line(int fd);
int		file_exists(char *filename);
void	verfiy_line(char *line, char *text);
void	free_utils(void);
void	print_error(const char *message, char *filename);
char	*deci_orint(char *str, char *text, char *line);
int		count_char(const char *str, char c);
int		have_space_in_rgb(char **split);
int		check_range_rgb(char **split, char *text);
void	free_line(char *line);
void	print_cub(void);
int		is_map_line(const char *line);
void	validate_map(void);
char	*ft_strnew_space(int size);
void	ft_error_exit(char *str, char *line);
void	print_cub(void);
int		verfiy_number(char *str, char *text);
void	fill_rgb(int value, int i, char *text);
char	*remove_newline(char *str);
int		is_carcter_valid(char c);
int		is_player_caracter(char c);
void	check_begin_end_line(void);
void	verfiy_line_c_f(char *line, char *text);
int		valid_begin_end_str(char *str);
void	check_resource(void);
void	init_verify(char **av);
int		line_empty(char *line);
void	load_lines(char *line);
int		check_order_map(void);
void	fill_map(char *line);
int		is_valid_vetor(int vet[]);
int		valid_begin_end_line(char *str);
void	check_tabs(int fd);
int		map_size(int fd);
void	print_dados(void);
void	init_map_dados(int ac, char **av);
void	init_rgb(void);
void	free_texture(void);
void	render_sides(double start_x, int i, double dist);
/* mililibx */
void init_player();
void init_player2();
int key_press(int keycode);
int key_release(int keycode);
void    ft_ini_minilibx(void);
int		free_mlx(void);
int		key_hook(int keycode);
int		mouse_hook(int key_code, int x, int y);
;
int	is_collision(double x, double y);
int is_collision_pixel(double x, double y);
void get_corner_player(double x, double y);
void	bresenham(int x0, int y0, int x1, int y1, int color);
void	my_mlx_pixel_put(int x, int y, int color);
void draw_player(double x, double y, int color);
void render_player(int color);
void move_player(void);
void clean_window(void);
int convert_to_hex(int rgb[]);
int get_texture_pixel(t_img *texture, int x, int y);
int calc_pixel_texture(int i, int start, int end, t_img *texture);
void init_texture(void);
double calc_distance(double x1, double y1, double x2, double y2);
void cast_horizontal(double angle, t_hit *hit);
void cast_vertical(double angle, t_hit *hit);
double calculate_angle(char oriet);
double distance(double x, double y);
void new_render_map(void);
void render_map(void);
void	render_frame(void);
void set_player_position(int x, int y);
void draw(int x, int y, int color);
bool in_map_bounds(double ray_x, double ray_y);
void move_up(float cos_angle, float sin_angle, int speed);
void move_down(float cos_angle, float sin_angle, int speed);
void move_right(float cos_angle, float sin_angle, int speed);
void move_left(float cos_angle, float sin_angle, int speed);
int proporcao(int start, int y, int end, int height);
void	move_press(float cos_angle, float sin_angle, int speed);
double	calculate_angle(char oriet);
double	calc_distance(double x1, double y1, double x2, double y2);
#endif