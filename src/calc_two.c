/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc_two.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:33:23 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/06 11:35:25 by ferda-si         ###   ########.fr       */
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

int hex_to_int(char *hex_cor)
{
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
