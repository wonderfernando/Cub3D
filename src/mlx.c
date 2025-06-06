#include "cub3d.h"

bool in_map_bounds(double ray_x, double ray_y) 
{
	int new_x = (int)(ray_x / init_cub()->map.tile_size);
	int new_y = (int)(ray_y / init_cub()->map.tile_size);
    return (new_x >= 0 && new_x < init_cub()->map.width) && (new_y >= 0 && new_y < init_cub()->map.height);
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
		free_texture();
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