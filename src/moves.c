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

int is_collision_pixel(int px, int py)
{
	int tile_size = init_cub()->map.tile_size;
	int player_size = tile_size / 4;
	int half = player_size / 2;

	// Cálculo da posição dos cantos (em pixels)
	int left   = px - half;
	int right  = px + half;
	int top    = py - half;
	int bottom = py + half;

	// Verificar os 4 cantos
	int corners[4][2] = {
		{left, top},       // canto superior esquerdo
		{right, top},      // canto superior direito
		{left, bottom},    // canto inferior esquerdo
		{right, bottom}    // canto inferior direito
	};

	for (int i = 0; i < 4; i++)
	{
		int cx = corners[i][0] / tile_size;
		int cy = corners[i][1] / tile_size;

		if (cx < 0 || cy < 0 || cx >= init_cub()->map.width || cy >= init_cub()->map.height)
			return (1); // Fora do mapa = colisão
		if (init_cub()->map.map[cy][cx] == '1')
			return (1); // Colidiu com parede
	}
	return (0); // Nenhuma colisão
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


int	is_collision(int x, int y)
{
	if (x < 0 || y < 0 || y >= init_cub()->map.height || x >= init_cub()->map.width)
		return (1);
	if (init_cub()->map.map[y][x] == '1')
		return (1);
	return (0);
}
void get_corner_player(int x, int y)
{
	if (!is_collision(x, y))
	{
		render_player_old(x, y, 0xFFFFFF);
		init_cub()->map.player_x = x;
		init_cub()->map.player_y = y;
	}
}

/* 
void move_right()
{
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = '0';
	//init_cub()->map.player_x++;
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = init_cub()->map.orientation;
}

void move_left()
{
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = '0';
	init_cub()->map.player_x--;
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = init_cub()->map.orientation;
}

void move_up()
{
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = '0';
	init_cub()->map.player_y--;
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = init_cub()->map.orientation;
}

void move_down()
{
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = '0';
	init_cub()->map.player_y++;
	init_cub()->map.map[init_cub()->map.player_y][init_cub()->map.player_x] = init_cub()->map.orientation;
}
 */