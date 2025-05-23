#include "cub3d.h"

int	my_mlx_pixel_put(int x, int y, int color)
{
	char	*dst;

	dst = init_cub()->mlx.addr + (y * init_cub()->mlx.line_length + x
			* (init_cub()->mlx.bits_per_pixel));
	*(unsigned int *)dst = color;
	return (0);
}

void draw(int x, int y, int color)
{
	printf("eweeewewweew\n");
    for (int i = 0; i < 10; i++) {
        for (int j = 0; j < 10; j++) {
            my_mlx_pixel_put(x + j, y + i, color);
		}
    }
}

void render_map(void)
{
    int x;
	int y;

	y = 0;
    while (init_cub()->map.map[y]) {
		x = 0;
        while (init_cub()->map.map[y][x]) {
            if (init_cub()->map.map[y][x] == '1')
                draw(x * 1920, y * 1080, 0xFFFFFF); // branco
            else if (init_cub()->map.map[y][x] == '0')
                draw(x * 1920, y * 1080, 0x000000); // preto
            else if (init_cub()->map.map[y][x] == 'N' || init_cub()->map.map[y][x] == 'S' || init_cub()->map.map[y][x] == 'E' || init_cub()->map.map[y][x] == 'W')
                draw(x * 10, y * 10, 0xFF0000); // vermelho
				x++;
		}
		y++;
    }
}

int	key_hook(int keycode)
{
	if (keycode == ESC)
	{
		free_mlx();
	}
	else
		printf("%d\n", keycode);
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
	init_cub()->mlx.win = mlx_new_window(init_cub()->mlx.mlx, 1920, 1080, "Cub3D");
	if (init_cub()->mlx.win == NULL)
	{
		perror("ERRO CRIANDO JANELA");
		free_mlx();
	}
	/* init_cub()->mlx.img = mlx_new_image(init_cub()->mlx.mlx, 1920, 1080);
    init_cub()->mlx.addr = mlx_get_data_addr(init_cub()->mlx.img,
        &init_cub()->mlx.bits_per_pixel, &init_cub()->mlx.line_length, &init_cub()->mlx.endian); */
	print_dados();
/* 	render_map();
	mlx_put_image_to_window(init_cub()->mlx.mlx, init_cub()->mlx.win, init_cub()->mlx.img, 0, 0); */
	mlx_key_hook(init_cub()->mlx.win, key_hook, NULL);
	mlx_mouse_hook(init_cub()->mlx.win, mouse_hook, NULL);
	mlx_loop(init_cub()->mlx.mlx);
}