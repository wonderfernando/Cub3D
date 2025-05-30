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

void get_corner_player(double x, double y)
{

	if (!is_collision_pixel(x, y))
	{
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
		return (1);
	return (0);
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