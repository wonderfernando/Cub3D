/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_funcs_two.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 10:57:18 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/06 10:58:16 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	dst = init_cub()->mlx.addr + (y * init_cub()->mlx.line_length + x * (init_cub()->mlx.bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void draw(int x, int y, int color)
{
	int i;
	int j;
	(void)color;
	(void)x;
	(void)y;
	i = 0;
    while(i < init_cub()->map.tile_size)
	{
        j = 0;
		while (j < init_cub()->map.tile_size)
		{
			if (DEBUG_MODE)
				my_mlx_pixel_put(x + j, y + i, color);
			j++;
		}
		i++;
    }
}

void draw_player(double x, double y, int color)
{
	int i;
	int j;

	int size = init_cub()->map.tile_size / 4;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			my_mlx_pixel_put(x - size / 2 + j, y - size / 2 + i, color);
			j++;
		}
		i++;
	}

}

void init_player(void)
{
	init_cub()->player.angle = calculate_angle(init_cub()->map.orientation);
	init_cub()->player.dir_x = cos(init_cub()->player.angle);
	init_cub()->player.dir_y = sin(init_cub()->player.angle);
	init_cub()->player.plane_x = -init_cub()->player.dir_y;
	init_cub()->player.plane_y = init_cub()->player.dir_x; 
}

void set_player_position(int x, int y)
{
	init_cub()->player.x = (double)(x * init_cub()->map.tile_size) + (double)(init_cub()->map.tile_size / 2);
	init_cub()->player.y = (double)(y * init_cub()->map.tile_size) + (double)(init_cub()->map.tile_size / 2);
}
