/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 14:55:16 by ferda-si          #+#    #+#             */
/*   Updated: 2025/05/26 15:21:07 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int is_collision_pixel(double px, double py)
{
	int tile_size = init_cub()->map.tile_size;
	int player_size = tile_size / 4;
	int half = player_size / 2;

	// Verificar os 4 cantos
	double corners[4][2] = {
		{px - half, py - half}, // topo esquerdo
		{px + half, py - half}, // topo direito
		{px - half, py + half}, // baixo esquerdo
		{px + half, py + half}  // baixo direito
	};

	for (int i = 0; i < 4; i++)
	{
		int cx = (int) corners[i][0] / tile_size;
		int cy = (int) corners[i][1] / tile_size;

		if (cx < 0 || cy < 0 || cx >= init_cub()->map.width || cy >= init_cub()->map.height)
			return (1); // Fora do mapa = colisão
		if (init_cub()->map.map[cy][cx] == '1')
			return (1); // Colidiu com parede
	}
	return (0); // Nenhuma colisão
}

int hex_to_int(char *hex_cor) {
    int resultado = 0;

    for (int i = 2; i < 8; i++) {  // Ignoramos "0x"
        resultado = resultado * 16;  // Multiplicamos pelo tamanho da base hexadecimal
        if (hex_cor[i] >= '0' && hex_cor[i] <= '9') {
            resultado += hex_cor[i] - '0';
        } else if (hex_cor[i] >= 'a' && hex_cor[i] <= 'f') {
            resultado += hex_cor[i] - 'a' + 10;
        }
    }

    return resultado;
}

int convert_to_hex(int rgb[])
{
	char hex_cor[9] = {'0','x', 0, 0, 0, 0, 0, 0, '\0'};
    char hex_digits[] = "0123456789abcdef";

    for (int i = 0; i < 3; i++) {
        int high = (rgb[i] >> 4) & 0xF;
        int low = rgb[i] & 0xF;
        hex_cor[2 + i * 2] = hex_digits[high];
        hex_cor[3 + i * 2] = hex_digits[low];
    }
	return (hex_to_int(hex_cor));
}

void get_corner_player(double x, double y)
{

	if (!is_collision_pixel(x, y))
	{
		if (DEBUG_MODE)
			render_player(0xFFFFFF); // Cor do jogador
		init_cub()->player.x = x;
		init_cub()->player.y = y;
	}
}

int dec_s(int x0, int x1)
{
	if (x0 < x1)
		return (1);
	else
		return (-1);
}

void	bresenham(int x0, int y0, int x1, int y1, int color)
{
	int dx = abs(x1 - x0);
	int dy = abs(y1 - y0);
	int sx = dec_s(x0, x1);
	int sy = dec_s(y0, y1);
	int err = dx - dy;

	while (1)
	{
		my_mlx_pixel_put(x0, y0, color);
		if (x0 == x1 && y0 == y1)
			break;
		int e2 = 2 * err;
		if (e2 > -dy)
		{
			err -= dy;
			x0 += sx;
		}
		if (e2 < dx)
		{
			err += dx;
			y0 += sy;
		}
	}
}


int	is_collision(double x, double y)
{
	int new_x = (int)(x / init_cub()->map.tile_size);
	int new_y = (int)(y / init_cub()->map.tile_size);
	
	if (new_x < 0 || new_y < 0 || new_y >= init_cub()->map.height || new_x >= init_cub()->map.width)
		return (1);
	if (init_cub()->map.map[new_y][new_x] == '1')
	{
		return (1);
	}
	return (0);
}
void clean_window(void)
{
	int x;
	int y;

	y = 0;
	while (y < HEIGHT)
	{
		x = 0;
		while (x < WIDTH)
		{
			my_mlx_pixel_put(x, y, 0x000000);
			x++;
		}
		y++;
	}
}

void init_player2()
{
    init_cub()->player.key_up = false;
    init_cub()->player.key_down = false;
    init_cub()->player.key_right = false;
    init_cub()->player.key_left = false;
    init_cub()->player.left_rotate = false;
    init_cub()->player.right_rotate = false;
}

int key_press(int keycode)
{
	if (keycode == ESC)
		free_mlx();
    if (keycode == CIMA)
        init_cub()->player.key_up = true;
    if (keycode == BAIXO)
        init_cub()->player.key_down = true;
    if (keycode == ESQUERDA)
        init_cub()->player.key_left = true;
    if (keycode == DIREITA)
        init_cub()->player.key_right = true;
    if (keycode == MENUS)
        init_cub()->player.left_rotate = true;
    if (keycode == MAIS)
        init_cub()->player.right_rotate = true;
	
    return 0;
}

int key_release(int keycode)
{
    if(keycode == CIMA)
        init_cub()->player.key_up = false;
    if(keycode == BAIXO)
        init_cub()->player.key_down = false;
    if(keycode == ESQUERDA)
        init_cub()->player.key_left = false;
    if(keycode == DIREITA)
        init_cub()->player.key_right = false;
    if(keycode == MENUS)
        init_cub()->player.left_rotate = false;
    if(keycode == MAIS)
        init_cub()->player.right_rotate = false;
    return 0;
}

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
    {
        init_cub()->player.x += cos_angle * speed;
        init_cub()->player.y += sin_angle * speed;
    }
    if (init_cub()->player.key_down)
    {
        init_cub()->player.x -= cos_angle * speed;
        init_cub()->player.y -= sin_angle * speed;
    }
    if (init_cub()->player.key_left)
    {
        init_cub()->player.x += sin_angle * speed;
        init_cub()->player.y -= cos_angle * speed;
    }
    if (init_cub()->player.key_right)
    {
        init_cub()->player.x -= sin_angle * speed;
        init_cub()->player.y += cos_angle * speed;
    }
}

int proporcao(int start, int y, int end, int height)
{
	if (end == 0) return 0;
	int t_y = (int)((y - start) * height / (end - start));
	if (t_y > height)
		t_y = height - 1;
	return (t_y);
}

int calc_pixel_texture(int start, int i, int end, t_img *texture)
{
	int por = proporcao(start, i, end, texture->height);
	double x = (init_cub()->player.wall_x * texture->width) / init_cub()->map.tile_size;
	if (x > texture->width)
		x = texture->width - 1;
	return (get_texture_pixel(texture, x, por));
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

int get_texture_pixel(t_img *texture, int x, int y)
{
    char *pixel;
    int color;

	// Verifica se as coordenadas estão dentro dos limites da textura
	if (x < 0 || x >= texture->width || y < 0 || y >= texture->height)
	{
		//printf("Coordenadas fora dos limites da textura: (%d, %d)\n", x, y);
		return 0; // Retorna uma cor padrão (preto) se estiver fora dos limites
	}

	// Verifica se a textura foi carregada corretamente
	if (!texture->addr)
	{
		//printf("Textura não carregada corretamente.\n");
		return 0; // Retorna uma cor padrão (preto) se a textura não estiver carregada
	}
    // Calcula a posição do pixel na memória
    pixel = texture->addr + (y * texture->line_length + x * (texture->bits_per_pixel / 8));
    // Copia o valor do pixel para um inteiro
    color = *(int *)pixel;

    return color;
}