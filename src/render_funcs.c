/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_funcs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 10:56:01 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/06 16:07:26 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void aux_render_map(int x, int y)
{
	if (init_cub()->map.map[y][x] == 'N' || init_cub()->map.map[y][x] == 'S' ||
		init_cub()->map.map[y][x] == 'E' || init_cub()->map.map[y][x] == 'W')
	{
		set_player_position(x, y);
		init_cub()->map.orientation = init_cub()->map.map[y][x];
		init_player();
		init_cub()->map.map[y][x] = '0';
	}
}

void render_map(void)
{
	int x;
	int y;
	int tile_w;
	int tile_h;

	tile_w = (WIDTH) / init_cub()->map.width;
	tile_h = (HEIGHT) / init_cub()->map.height;
	if (tile_w < tile_h)
		init_cub()->map.tile_size = tile_w;
	else
		init_cub()->map.tile_size = tile_h;
	y = 0;
	while (y < init_cub()->map.height)
	{
		x = 0;
		while (x < init_cub()->map.width)
		{
			aux_render_map(x, y);
			x++;
		}
		y++;
	}
}

int	ft_textura(int start_y, int y, int end_y,int dec)
{
	if (dec == 1)
		return (calc_pixel_texture(start_y, y, end_y, &init_cub()->img_west)); // (Oeste)
	if (dec == 2)
		return (calc_pixel_texture(start_y, y, end_y, &init_cub()->img_east)); // (Leste)
	if (dec == 3)
		return (calc_pixel_texture (start_y, y, end_y, &init_cub()->img_south)); // (Sul)
	if (dec == 4)
		return (calc_pixel_texture(start_y, y, end_y, &init_cub()->img_north)); // (Norte)
	return (0);
}

void render_side(double start_x, int *y, int line_height, int i)
{
	int start_y;
	int end_y;

	start_y = (HEIGHT - line_height) / 2;
	end_y = start_y + line_height;
	while (*y < end_y)
	{
		if (init_cub()->player.side == 0)
		{
			if ((start_x > M_PI / 2) && start_x < (M_PI + (M_PI / 2)))
				my_mlx_pixel_put(i, *y, ft_textura(start_y, *y, end_y, 1)); // (Oeste)
			else
				my_mlx_pixel_put(i, *y, ft_textura(start_y, *y, end_y, 2)); // (Leste)
		}
		else
		{
			if (start_x > 0 && start_x < M_PI)
				my_mlx_pixel_put(i, *y, ft_textura(start_y, *y, end_y, 3)); // (Sul)
			else
				my_mlx_pixel_put(i, *y, ft_textura(start_y, *y, end_y, 4)); // (Norte)
		}
		(*y)++;
	}
}

void render_sides(double start_x, int i, double dist)
{
	double line_height;
	int start_y;
	int y;

	line_height = (init_cub()->map.tile_size / dist) * (WIDTH / 2);
	start_y = (HEIGHT - line_height) / 2;
	y = 0;
	while (y < start_y)
		my_mlx_pixel_put(i, y++, convert_to_hex(init_cub()->data.ceiling_color));
	render_side(start_x, &y, line_height, i);

	while (y < HEIGHT)
		my_mlx_pixel_put(i, y++, convert_to_hex(init_cub()->data.floor_color));
}

void draw_line(double start_x, int i)
{
	t_hit h_hit;
	t_hit v_hit;
	double dist;

	cast_horizontal(start_x, &h_hit);
	cast_vertical(start_x, &v_hit);
	if (!v_hit.found || (h_hit.found && h_hit.distance < v_hit.distance))
	{
		dist = h_hit.distance;
		init_cub()->player.wall_x = fmod(h_hit.x, init_cub()->map.tile_size);
		init_cub()->player.side = 1;
	}
	else
	{
		dist = v_hit.distance;
		init_cub()->player.wall_x = fmod(v_hit.y, init_cub()->map.tile_size);
		init_cub()->player.side = 0;
	}
	render_sides(start_x, i, dist);
}

void render_frame(void)
{
	double fraction;
	double start_x;
	int i;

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
	mlx_put_image_to_window(init_cub()->mlx.mlx,\
		init_cub()->mlx.win, init_cub()->mlx.img, 0, 0);
}
