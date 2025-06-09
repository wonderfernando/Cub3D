/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc_two.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:33:23 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 16:07:53 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	set_corner_player(double corners[4][2], double px, double py)
{
	int	tile_size;
	int	player_size;
	int	half;

	tile_size = init_cub()->map.tile_size;
	player_size = tile_size / 4;
	half = player_size / 2;
	corners[0][0] = px - half;
	corners[0][1] = py - half;
	corners[1][0] = px + half;
	corners[1][1] = py - half;
	corners[2][0] = px - half;
	corners[2][1] = py + half;
	corners[3][0] = px + half;
	corners[3][1] = py + half;
}

int	is_collision_pixel(double px, double py)
{
	double	corners[4][2];
	int		i;
	int		cx;
	int		cy;

	set_corner_player(corners, px, py);
	i = 0;
	while (i < 4)
	{
		cx = (int)corners[i][0] / init_cub()->map.tile_size;
		cy = (int)corners[i][1] / init_cub()->map.tile_size;
		if (cx < 0 || cy < 0 || cx >= init_cub()->\
				map.width || cy >= init_cub()->map.height)
			return (1);
		if (init_cub()->map.map[cy][cx] == '1')
			return (1);
		i++;
	}
	return (0);
}

int	hex_to_int(char *hex_cor)
{
	int	resultado;
	int	i;

	resultado = 0;
	i = 2;
	while (i < 8)
	{
		resultado = resultado * 16;
		if (hex_cor[i] >= '0' && hex_cor[i] <= '9')
			resultado += hex_cor[i] - '0';
		else if (hex_cor[i] >= 'a' && hex_cor[i] <= 'f')
			resultado += hex_cor[i] - 'a' + 10;
		i++;
	}
	return (resultado);
}

int	convert_to_hex(int rgb[])
{
	char	hex_cor[9];
	char	*hex_digits;
	int		i;
	int		high;
	int		low;

	hex_digits = "0123456789abcdef";
	hex_cor[0] = '0';
	hex_cor[1] = 'x';
	i = 2;
	while (i < 8)
		hex_cor[i++] = 0;
	hex_cor[i] = '\0';
	i = 0;
	while (i < 3)
	{
		high = (rgb[i] >> 4) & 0xF;
		low = rgb[i] & 0xF;
		hex_cor[2 + i * 2] = hex_digits[high];
		hex_cor[3 + i * 2] = hex_digits[low];
		i++;
	}
	return (hex_to_int(hex_cor));
}

int	dec_s(int x0, int x1)
{
	if (x0 < x1)
		return (1);
	else
		return (-1);
}
