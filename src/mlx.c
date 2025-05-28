#include "cub3d.h"

void	my_mlx_pixel_put(int x, int y, int color)
{
	char	*dst;

	dst = init_cub()->mlx.addr + (y * init_cub()->mlx.line_length + x * (init_cub()->mlx.bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void draw(int x, int y, int color)
{
	int i;
	int j;

	i = 0;
    while(i < init_cub()->map.tile_size)
	{
        j = 0;
		while (j < init_cub()->map.tile_size)
		{
			my_mlx_pixel_put(x + j, y + i, color);
			j++;
		}
		i++;
    }
}

void draw_player(int x, int y, int color)
{
	int i;
	int j;

	i = 0;
    while(i < init_cub()->map.tile_size / 4)
	{
        j = 0;
		while (j < init_cub()->map.tile_size / 4)
		{
			my_mlx_pixel_put(x + j, y + i, color);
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
	init_cub()->player.x = 0;
	init_cub()->player.y = 0;
	init_cub()->player.angle = calculate_angle(init_cub()->map.orientation);
	init_cub()->player.dir_x = cos(init_cub()->player.angle);
	init_cub()->player.dir_y = sin(init_cub()->player.angle);
	init_cub()->player.plane_x = -init_cub()->player.dir_y;
	init_cub()->player.plane_y = init_cub()->player.dir_x; 
}

void render_map(void)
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
           else if (init_cub()->map.map[y][x] == 'N' || init_cub()->map.map[y][x] == 'S' || \
				init_cub()->map.map[y][x] == 'E' || init_cub()->map.map[y][x] == 'W')
                {
					init_cub()->map.player_x = x;
					init_cub()->map.player_y= y;
					init_cub()->map.orientation = init_cub()->map.map[y][x];
					init_cub()->map.map[y][x] = '0'; // Remove player from map
					draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFFFFFF);
				}
				x++;
		}
		y++;
    }
}

void render_player_old(int x, int y,int color)
{
	x = init_cub()->map.player_x * init_cub()->map.tile_size + (init_cub()->map.tile_size / 2);
	y = init_cub()->map.player_y * init_cub()->map.tile_size + (init_cub()->map.tile_size / 2);
	draw_player(x, y, color);
}

void render_player(void)
{
	int x;
	int y;

	x = init_cub()->map.player_x * init_cub()->map.tile_size + (init_cub()->map.tile_size / 2);
	y = init_cub()->map.player_y * init_cub()->map.tile_size + (init_cub()->map.tile_size / 2);
	draw_player(x, y, 0x0000FF);
}

void	render_frame(void)
{
	
	render_player();
	mlx_put_image_to_window(init_cub()->mlx.mlx, init_cub()->mlx.win, init_cub()->mlx.img, 0, 0);
}

int	key_hook(int keycode)
{
	if (keycode == ESC)
	{
		free_mlx();
	}
	else if (keycode == DIREITA)
	{
		get_corner_player(init_cub()->map.player_x + 1, init_cub()->map.player_y);
		render_frame();
	}
	else if (keycode == CIMA)
	{
		get_corner_player(init_cub()->map.player_x, init_cub()->map.player_y - 1);
		render_frame();
	}
	else if (keycode == BAIXO)
	{
		get_corner_player(init_cub()->map.player_x, init_cub()->map.player_y + 1);
		render_frame();
	}
	else if (keycode == ESQUERDA)
	{
		get_corner_player(init_cub()->map.player_x - 1, init_cub()->map.player_y);
		render_frame();
	}
	else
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
	init_cub()->mlx.win = mlx_new_window(init_cub()->mlx.mlx, 1920 / 2, 1080 / 2, "Cub3D");
	if (init_cub()->mlx.win == NULL)
	{
		perror("ERRO CRIANDO JANELA");
		free_mlx();
	}
	init_cub()->mlx.img = mlx_new_image(init_cub()->mlx.mlx, 1920 / 2, 1080 / 2);
    init_cub()->mlx.addr = mlx_get_data_addr(init_cub()->mlx.img,
        &init_cub()->mlx.bits_per_pixel, &init_cub()->mlx.line_length, &init_cub()->mlx.endian);
	print_dados();
 	render_map();
	mlx_put_image_to_window(init_cub()->mlx.mlx, init_cub()->mlx.win, init_cub()->mlx.img, 0, 0);
	mlx_key_hook(init_cub()->mlx.win, key_hook, NULL);
	mlx_mouse_hook(init_cub()->mlx.win, mouse_hook, NULL);
	mlx_hook(init_cub()->mlx.win, 17, 0, free_mlx, NULL);
	mlx_loop(init_cub()->mlx.mlx);
}