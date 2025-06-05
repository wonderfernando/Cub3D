#include "cub3d.h"

bool in_map_bounds(double ray_x, double ray_y) {
	int new_x = (int)(ray_x / init_cub()->map.tile_size);
	int new_y = (int)(ray_y / init_cub()->map.tile_size);
    return (new_x >= 0 && new_x < init_cub()->map.width) && (new_y >= 0 && new_y < init_cub()->map.height);
}

void	my_mlx_pixel_put(int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	dst = init_cub()->mlx.addr + (y * init_cub()->mlx.line_length + x * (init_cub()->mlx.bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void draw(int x, int y, int color)
{
	int i;
	int j;
	(void)color;
	(void)x;
	(void)y;
	i = 0;
    while(i < init_cub()->map.tile_size)
	{
        j = 0;
		while (j < init_cub()->map.tile_size)
		{
			if (DEBUG_MODE)
				my_mlx_pixel_put(x + j, y + i, color);
			j++;
		}
		i++;
    }
}

void draw_player(double x, double y, int color)
{
	int i;
	int j;

	int size = init_cub()->map.tile_size / 4;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			my_mlx_pixel_put(x - size / 2 + j, y - size / 2 + i, color);
			j++;
		}
		i++;
	}

}

double calculate_angle(char oriet)
{
	if (oriet == 'N')
		return (270 * (M_PI / 180));
	else if (oriet == 'S')
		return (90 * (M_PI / 180));
	else if (oriet == 'E')
		return (0);
	else if (oriet == 'W')
		return (180 * (M_PI / 180));
	return (0);
}

void init_player(void)
{
	init_cub()->player.angle = calculate_angle(init_cub()->map.orientation);
	init_cub()->player.dir_x = cos(init_cub()->player.angle);
	init_cub()->player.dir_y = sin(init_cub()->player.angle);
	init_cub()->player.plane_x = -init_cub()->player.dir_y;
	init_cub()->player.plane_y = init_cub()->player.dir_x; 
}

void set_player_position(int x, int y)
{
	init_cub()->player.x = (double)(x * init_cub()->map.tile_size) + (double)(init_cub()->map.tile_size / 2);
	init_cub()->player.y = (double)(y * init_cub()->map.tile_size) + (double)(init_cub()->map.tile_size / 2);
}

void new_render_map(void)
{
    int x;
	int y;
	int map_w = init_cub()->map.width;
	int map_h = init_cub()->map.height;

	int tile_w = (1920 / 2) / map_w;
	int tile_h = (1080  / 2) / map_h;
	init_cub()->map.tile_size = tile_w < tile_h ? tile_w : tile_h;

	y = 0;
    while (y < init_cub()->map.height) {
		x = 0;
        while (x < init_cub()->map.width) {
            if (init_cub()->map.map[y][x] == '1')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFF0000);
            else if (init_cub()->map.map[y][x] == '0')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFFFFFF);
			x++;
		}
		y++;
    }
}

void render_map(void)
{
    int x;
	int y;
	int map_w = init_cub()->map.width;
	int map_h = init_cub()->map.height;
	int tile_w = (WIDTH) / map_w;
	int tile_h = (HEIGHT) / map_h;
	init_cub()->map.tile_size = tile_w < tile_h ? tile_w : tile_h;

	y = 0;
    while (y < init_cub()->map.height) {
		x = 0;
        while (x < init_cub()->map.width) {
            if (init_cub()->map.map[y][x] == '1')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFF0000);
            else if (init_cub()->map.map[y][x] == '0')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFFFFFF);
           else if (init_cub()->map.map[y][x] == 'N' || init_cub()->map.map[y][x] == 'S' || \
				init_cub()->map.map[y][x] == 'E' || init_cub()->map.map[y][x] == 'W')
                {
					set_player_position(x, y);
					init_cub()->map.orientation = init_cub()->map.map[y][x];
					init_player();
					init_cub()->map.map[y][x] = '0';
					draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFFFFFF);
				}
				x++;
		}
		y++;
    }
}

double distance(double x, double y){
	return sqrt(x * x + y * y);
}

static double calc_distance(double x1, double y1, double x2, double y2)
{
	return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}
// Interseção horizontal
static void cast_horizontal(double angle, t_hit *hit)
{
	double y_step, x_step;
	hit->found = 0;
	if (sin(angle) > 0)
		hit->y = floor(init_cub()->player.y / init_cub()->map.tile_size) * init_cub()->map.tile_size + init_cub()->map.tile_size;
	else
		hit->y = floor(init_cub()->player.y / init_cub()->map.tile_size) * init_cub()->map.tile_size - 0.0001;
	hit->x = init_cub()->player.x + (hit->y - init_cub()->player.y) / tan(angle);
	y_step = init_cub()->map.tile_size * (sin(angle) > 0 ? 1 : -1);
	x_step = y_step / tan(angle);
	double ray_x = hit->x;
	double ray_y = hit->y;
	while (!hit->found && in_map_bounds(ray_x, ray_y)) {
		if (is_collision(ray_x, ray_y)) {
			hit->found = 1;
			hit->x = ray_x;
			hit->y = ray_y;
			hit->distance = calc_distance(init_cub()->player.x, init_cub()->player.y, ray_x, ray_y);
		}
		ray_x += x_step;
		ray_y += y_step;
	}
}
// Interseção vertical
static void cast_vertical(double angle, t_hit *hit)
{
	double x_step, y_step;
	hit->found = 0;
	if (cos(angle) > 0)
		hit->x = floor(init_cub()->player.x / init_cub()->map.tile_size) * init_cub()->map.tile_size + init_cub()->map.tile_size;
	else
		hit->x = floor(init_cub()->player.x / init_cub()->map.tile_size) * init_cub()->map.tile_size - 0.0001;
	hit->y = init_cub()->player.y + (hit->x - init_cub()->player.x) * tan(angle);
	x_step = init_cub()->map.tile_size * (cos(angle) > 0 ? 1 : -1);
	y_step = x_step * tan(angle);
	double ray_x = hit->x;
	double ray_y = hit->y;
	while (!hit->found && in_map_bounds(ray_x, ray_y)) {
		if (is_collision(ray_x, ray_y)) {
			hit->found = 1;
			hit->x = ray_x;
			hit->y = ray_y;
			hit->distance = calc_distance(init_cub()->player.x, init_cub()->player.y, ray_x, ray_y);
		}
		ray_x += x_step;
		ray_y += y_step;
	}
}

void draw_line(double start_x, int i)
{
	t_hit h_hit, v_hit;
	cast_horizontal(start_x, &h_hit);
	cast_vertical(start_x, &v_hit);
	double dist;
	int side;
	if (!v_hit.found || (h_hit.found && h_hit.distance < v_hit.distance)) {
		dist = h_hit.distance;
		init_cub()->player.wall_x = fmod(h_hit.x, init_cub()->map.tile_size);
		side = 1;
	} else {
		dist = v_hit.distance;
		init_cub()->player.wall_x = fmod(v_hit.y, init_cub()->map.tile_size);
		side = 0;
	}
	double line_height = (init_cub()->map.tile_size / dist) * (WIDTH / 2);
	int start_y = (HEIGHT - line_height) / 2;
	int end_y = start_y + line_height;
	int y = 0;
	while (y < start_y)
		my_mlx_pixel_put(i, y++, convert_to_hex(init_cub()->data.ceiling_color));
	int aux = y;
	while (y < end_y)
	{
		if (side == 0)
		{
			if ((start_x > M_PI / 2) && start_x < (M_PI + (M_PI / 2)))
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_west)); // Azul (Oeste)
			else
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_east)); // Vermelho (Leste)
		}
		else
		{
			if (start_x > 0 && start_x < M_PI)
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_south)); // Amarelo (Sul)
			else
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_north)); // Branco (Norte)
		}
		y++;
	}
	while (y < HEIGHT)
		my_mlx_pixel_put(i, y++, convert_to_hex(init_cub()->data.floor_color));

}


void render_player(int color)
{
	draw_player(init_cub()->player.x, init_cub()->player.y, color);
}

void	render_frame(void)
{
	if (DEBUG_MODE)
	{
		new_render_map();
		render_player(0x0000FF);
	}
	clean_window();
	double fraction = M_PI / 3 / (WIDTH);
    double start_x = init_cub()->player.angle - M_PI / 6;
    int i = 0;
	/* printf("FRACTION: %f\n", fraction);
	printf("player angle: %f\n", init_cub()->player.angle);
	printf("FRACTION * WIDTH: %f\n", start_x + (fraction * (WIDTH/2))); */

    while(i < (WIDTH))
    {
        draw_line(start_x, i);
        start_x += fraction;
		if (start_x > 2 * M_PI)
			start_x -= 2 * M_PI;
		if (start_x < 0)
			start_x += 2 * M_PI;
        i++;
    }
	mlx_put_image_to_window(init_cub()->mlx.mlx, init_cub()->mlx.win, init_cub()->mlx.img, 0, 0);
}

int	key_hook(int keycode)
{
	int speed = 1;
    double angle_speed = 0.02;
    double cos_angle = cos(init_cub()->player.angle);
    double sin_angle = sin(init_cub()->player.angle);

    if (keycode == init_cub()->player.right_rotate)
    {
		init_cub()->player.angle -= angle_speed;
	}
    if (keycode == init_cub()->player.left_rotate)
	{
        init_cub()->player.angle += angle_speed;
	}
	if (init_cub()->player.angle > 2 * M_PI)
		init_cub()->player.angle -= 2 * M_PI;
	if (init_cub()->player.angle < 0)
		init_cub()->player.angle += 2 * M_PI;

	if (init_cub()->player.key_up)
    {
		get_corner_player(init_cub()->player.x + cos_angle * speed, init_cub()->player.y + sin_angle * speed);
    }
    if (init_cub()->player.key_down)
    {
		get_corner_player(init_cub()->player.x - cos_angle * speed, init_cub()->player.y - sin_angle * speed);
    }
    if (init_cub()->player.key_left)
    {
        get_corner_player(init_cub()->player.x + sin_angle * speed, init_cub()->player.y - cos_angle * speed);
    }
    if (init_cub()->player.key_right)
    {
		get_corner_player(init_cub()->player.x - sin_angle * speed, init_cub()->player.y + cos_angle * speed);
    }
	render_frame();
	return (0);
}

int	mouse_hook(int key_code, int x, int y)
{
	(void) x;
	(void) y;
	printf("%d\n", key_code);
	return (0);
}

int    free_mlx(void)
{
	if (init_cub()->mlx.img != NULL)
        mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->mlx.img);
    if (init_cub()->mlx.win != NULL)
        mlx_destroy_window(init_cub()->mlx.mlx, init_cub()->mlx.win);
    if (init_cub()->mlx.mlx != NULL)
	{
		mlx_destroy_display(init_cub()->mlx.mlx);
        free(init_cub()->mlx.mlx);
	}
	free_utils();
    exit(1);
	return (0);
}

void    ft_ini_minilibx(void)
{
    init_cub()->mlx.mlx = mlx_init();
	init_cub()->mlx.win = mlx_new_window(init_cub()->mlx.mlx, WIDTH, HEIGHT, "Cub3D");
	if (init_cub()->mlx.win == NULL)
	{
		perror("ERRO CRIANDO JANELA");
		free_mlx();
	}
	init_player2();
	init_texture();
	init_cub()->mlx.img = mlx_new_image(init_cub()->mlx.mlx, WIDTH, HEIGHT);
    init_cub()->mlx.addr = mlx_get_data_addr(init_cub()->mlx.img,
        &init_cub()->mlx.bits_per_pixel, &init_cub()->mlx.line_length, &init_cub()->mlx.endian);
	print_dados();
 	render_map();
	mlx_put_image_to_window(init_cub()->mlx.mlx, init_cub()->mlx.win, init_cub()->mlx.img, 0, 0);
	mlx_loop_hook(init_cub()->mlx.mlx, key_hook, NULL);
	mlx_hook(init_cub()->mlx.win, 17, 0, free_mlx, NULL);
	mlx_hook(init_cub()->mlx.win, 2, 1L<<0, key_press, NULL);
	mlx_hook(init_cub()->mlx.win, 3, 1L<<1, key_release, NULL);
	mlx_loop(init_cub()->mlx.mlx);
}