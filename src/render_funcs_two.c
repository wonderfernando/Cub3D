/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_funcs_two.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 10:57:18 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 16:33:16 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	my_mlx_pixel_put(int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIDTH || y >= HEIGHT)
		return ;
	dst = init_cub()->mlx.addr + (y * init_cub()->\
		mlx.line_length + x * (init_cub()->mlx.bits_per_pixel / 8));
	*(unsigned int *)dst = color;
}

void	init_player(void)
{
	init_cub()->player.angle = calculate_angle(init_cub()->map.orientation);
	init_cub()->player.dir_x = cos(init_cub()->player.angle);
	init_cub()->player.dir_y = sin(init_cub()->player.angle);
	init_cub()->player.plane_x = -init_cub()->player.dir_y;
	init_cub()->player.plane_y = init_cub()->player.dir_x;
}

void	set_player_position(int x, int y)
{
	init_cub()->player.x = (double)(x * init_cub()->\
		map.tile_size) + (double)(init_cub()->map.tile_size / 2);
	init_cub()->player.y = (double)(y * init_cub()->\
		map.tile_size) + (double)(init_cub()->map.tile_size / 2);
}

void	draw_line(double start_x, int i)
{
	t_hit	h_hit;
	t_hit	v_hit;
	double	dist;
	double	wall_x;

	cast_horizontal(start_x, &h_hit);
	cast_vertical(start_x, &v_hit);
	if (!v_hit.found || (h_hit.found && h_hit.distance < v_hit.distance))
	{
		wall_x = fmod(h_hit.x, init_cub()->map.tile_size);
		dist = h_hit.distance;
		init_cub()->player.wall_x = wall_x;
		init_cub()->player.side = 1;
	}
	else
	{
		wall_x = fmod(v_hit.y, init_cub()->map.tile_size);
		dist = v_hit.distance;
		init_cub()->player.wall_x = wall_x;
		init_cub()->player.side = 0;
	}
	render_sides(start_x, i, dist);
}

void	render_frame(void)
{
	double	fraction;
	double	start_x;
	int		i;

	fraction = M_PI / 3 / (WIDTH);
	start_x = init_cub()->player.angle - M_PI / 6;
	i = 0;
	clean_window();
	while (i < (WIDTH))
	{
		draw_line(start_x, i);
		start_x += fraction;
		if (start_x > 2 * M_PI)
			start_x -= 2 * M_PI;
		if (start_x < 0)
			start_x += 2 * M_PI;
		i++;
	}
	mlx_put_image_to_window(init_cub()->mlx.mlx, \
			init_cub()->mlx.win, init_cub()->mlx.img, 0, 0);
}
