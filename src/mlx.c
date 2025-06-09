/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgouveia <cgouveia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 14:58:35 by cgouveia          #+#    #+#             */
/*   Updated: 2025/06/09 16:00:23 by cgouveia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	key_hook_press(float cos_angle, float sin_angle, int speed)
{
	if (init_cub()->player.key_up)
	{
		get_corner_player(init_cub()->player.x + cos_angle * speed, \
		init_cub()->player.y + sin_angle * speed);
	}
	if (init_cub()->player.key_down)
	{
		get_corner_player(init_cub()->player.x - cos_angle * speed, \
		init_cub()->player.y - sin_angle * speed);
	}
	if (init_cub()->player.key_left)
	{
		get_corner_player(init_cub()->player.x + sin_angle * speed, \
		init_cub()->player.y - cos_angle * speed);
	}
	if (init_cub()->player.key_right)
	{
		get_corner_player(init_cub()->player.x - sin_angle * speed, \
		init_cub()->player.y + cos_angle * speed);
	}
}

int	key_hook(int keycode)
{
	double	angle_speed;
	double	cos_angle;
	double	sin_angle;
	int		speed;

	speed = 1;
	angle_speed = 0.02;
	cos_angle = cos(init_cub()->player.angle);
	sin_angle = sin(init_cub()->player.angle);
	if (keycode == init_cub()->player.right_rotate)
		init_cub()->player.angle -= angle_speed;
	if (keycode == init_cub()->player.left_rotate)
		init_cub()->player.angle += angle_speed;
	if (init_cub()->player.angle > 2 * M_PI)
		init_cub()->player.angle -= 2 * M_PI;
	if (init_cub()->player.angle < 0)
		init_cub()->player.angle += 2 * M_PI;
	key_hook_press(cos_angle, sin_angle, speed);
	render_frame();
	return (0);
}

int	free_mlx(void)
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

void	ft_mlx_loop(void)
{
	mlx_loop_hook(init_cub()->mlx.mlx, key_hook, NULL);
	mlx_hook(init_cub()->mlx.win, 17, 0, free_mlx, NULL);
	mlx_hook(init_cub()->mlx.win, 2, 1L << 0, key_press, NULL);
	mlx_hook(init_cub()->mlx.win, 3, 1L << 1, key_release, NULL);
	mlx_loop(init_cub()->mlx.mlx);
}

void	ft_ini_minilibx(void)
{
	void	*win;
	void	*img;
	char	*addr;

	init_cub()->mlx.mlx = mlx_init();
	win = mlx_new_window(init_cub()->mlx.mlx, WIDTH, HEIGHT, "Cub3D");
	init_cub()->mlx.win = win;
	if (init_cub()->mlx.win == NULL)
	{
		perror("ERRO CRIANDO JANELA");
		free_mlx();
	}
	init_player2();
	init_texture();
	img = mlx_new_image(init_cub()->mlx.mlx, WIDTH, HEIGHT);
	init_cub()->mlx.img = img;
	addr = mlx_get_data_addr(init_cub()->mlx.img, \
		&init_cub()->mlx.bits_per_pixel, &init_cub()->mlx.line_length, \
		&init_cub()->mlx.endian);
	init_cub()->mlx.addr = addr;
	print_dados();
	render_map();
	mlx_put_image_to_window(init_cub()->mlx.mlx, init_cub()->mlx.win, \
	init_cub()->mlx.img, 0, 0);
	ft_mlx_loop();
}
