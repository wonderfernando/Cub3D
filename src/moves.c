/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 14:55:16 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/06 12:27:47 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void move_player(void)
{
	int speed = 3;
	float angle_speed = 0.03;
	float cos_angle = cos(init_cub()->player.angle);
	float sin_angle = sin(init_cub()->player.angle);

	if (init_cub()->player.left_rotate)
		init_cub()->player.angle -= angle_speed;
	if (init_cub()->player.right_rotate)
		init_cub()->player.angle += angle_speed;
	if (init_cub()->player.angle > 2 * M_PI)
		init_cub()->player.angle = 0;
	if (init_cub()->player.angle < 0)
		init_cub()->player.angle = 2 * M_PI;

	if (init_cub()->player.key_up)
		move_up(cos_angle, sin_angle, speed);
	if (init_cub()->player.key_down)
		move_down(cos_angle, sin_angle, speed);	
	if (init_cub()->player.key_left)
		move_left(cos_angle, sin_angle, speed);
	if (init_cub()->player.key_right)
		move_left(cos_angle, sin_angle, speed);
}

int proporcao(int start, int y, int end, int height)
{
	if (end == 0)
		return 0;
	int t_y = (int)((y - start) * height / (end - start));
	if (t_y > height)
		t_y = height - 1;
	return (t_y);
}

void init_texture(void)
{
	init_cub()->img_north.img = mlx_xpm_file_to_image(init_cub()->mlx.mlx, init_cub()->data.north, &init_cub()->img_north.width, &init_cub()->img_north.height);
	init_cub()->img_north.addr = mlx_get_data_addr(init_cub()->img_north.img, &init_cub()->img_north.bits_per_pixel, &init_cub()->img_north.line_length, &init_cub()->img_north.endian);
	init_cub()->img_south.img = mlx_xpm_file_to_image(init_cub()->mlx.mlx, init_cub()->data.south, &init_cub()->img_south.width, &init_cub()->img_south.height);
	init_cub()->img_south.addr = mlx_get_data_addr(init_cub()->img_south.img, &init_cub()->img_south.bits_per_pixel, &init_cub()->img_south.line_length, &init_cub()->img_south.endian);
	init_cub()->img_west.img = mlx_xpm_file_to_image(init_cub()->mlx.mlx, init_cub()->data.west, &init_cub()->img_west.width, &init_cub()->img_west.height);
	init_cub()->img_west.addr = mlx_get_data_addr(init_cub()->img_west.img, &init_cub()->img_west.bits_per_pixel, &init_cub()->img_west.line_length, &init_cub()->img_west.endian);
	init_cub()->img_east.img = mlx_xpm_file_to_image(init_cub()->mlx.mlx, init_cub()->data.east, &init_cub()->img_east.width, &init_cub()->img_east.height);
	init_cub()->img_east.addr = mlx_get_data_addr(init_cub()->img_east.img, &init_cub()->img_east.bits_per_pixel, &init_cub()->img_east.line_length, &init_cub()->img_east.endian);
}

void	free_texture()
{
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_east.img);
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_west.img);
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_south.img);
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_north.img);

/* 	free(init_cub()->img_north.addr);
	free(init_cub()->img_east.addr);
	free(init_cub()->img_south.addr);
	free(init_cub()->img_west.addr); */
	

}

int get_texture_pixel(t_img *texture, int x, int y)
{
	char *pixel;
	int color;

	// Verifica se as coordenadas estão dentro dos limites da textura
	if (x < 0 || x >= texture->width || y < 0 || y >= texture->height)
	{
		// printf("Coordenadas fora dos limites da textura: (%d, %d)\n", x, y);
		return 0; // Retorna uma cor padrão (preto) se estiver fora dos limites
	}

	// Verifica se a textura foi carregada corretamente
	if (!texture->addr)
	{
		// printf("Textura não carregada corretamente.\n");
		return 0; // Retorna uma cor padrão (preto) se a textura não estiver carregada
	}
	// Calcula a posição do pixel na memória
	pixel = texture->addr + (y * texture->line_length + x * (texture->bits_per_pixel / 8));
	// Copia o valor do pixel para um inteiro
	color = *(int *)pixel;

	return color;
}
