/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   render_funcs.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 10:56:01 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/06 11:22:05 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"


void new_render_map(void)
{
    int x;
	int y;
	int map_w = init_cub()->map.width;
	int map_h = init_cub()->map.height;

	int tile_w = (1920 / 2) / map_w;
	int tile_h = (1080  / 2) / map_h;
	init_cub()->map.tile_size = tile_w < tile_h ? tile_w : tile_h;

	y = 0;
    while (y < init_cub()->map.height) {
		x = 0;
        while (x < init_cub()->map.width) {
            if (init_cub()->map.map[y][x] == '1')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFF0000);
            else if (init_cub()->map.map[y][x] == '0')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFFFFFF);
			x++;
		}
		y++;
    }
}

void render_map(void)
{
    int x;
	int y;
	int map_w = init_cub()->map.width;
	int map_h = init_cub()->map.height;
	int tile_w = (WIDTH) / map_w;
	int tile_h = (HEIGHT) / map_h;
	init_cub()->map.tile_size = tile_w < tile_h ? tile_w : tile_h;

	y = 0;
    while (y < init_cub()->map.height) {
		x = 0;
        while (x < init_cub()->map.width) {
            if (init_cub()->map.map[y][x] == '1')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFF0000);
            else if (init_cub()->map.map[y][x] == '0')
                draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFFFFFF);
           else if (init_cub()->map.map[y][x] == 'N' || init_cub()->map.map[y][x] == 'S' || \
				init_cub()->map.map[y][x] == 'E' || init_cub()->map.map[y][x] == 'W')
                {
					set_player_position(x, y);
					init_cub()->map.orientation = init_cub()->map.map[y][x];
					init_player();
					init_cub()->map.map[y][x] = '0';
					draw(x * init_cub()->map.tile_size, y * init_cub()->map.tile_size, 0xFFFFFF);
				}
				x++;
		}
		y++;
    }
}

void draw_line(double start_x, int i)
{
	t_hit h_hit, v_hit;
	cast_horizontal(start_x, &h_hit);
	cast_vertical(start_x, &v_hit);
	double dist;
	int side;
	if (!v_hit.found || (h_hit.found && h_hit.distance < v_hit.distance)) {
		dist = h_hit.distance;
		init_cub()->player.wall_x = fmod(h_hit.x, init_cub()->map.tile_size);
		side = 1;
	} else {
		dist = v_hit.distance;
		init_cub()->player.wall_x = fmod(v_hit.y, init_cub()->map.tile_size);
		side = 0;
	}
	double line_height = (init_cub()->map.tile_size / dist) * (WIDTH / 2);
	int start_y = (HEIGHT - line_height) / 2;
	int end_y = start_y + line_height;
	int y = 0;
	while (y < start_y)
		my_mlx_pixel_put(i, y++, convert_to_hex(init_cub()->data.ceiling_color));
	int aux = y;
	while (y < end_y)
	{
		if (side == 0)
		{
			if ((start_x > M_PI / 2) && start_x < (M_PI + (M_PI / 2)))
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_west)); // Azul (Oeste)
			else
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_east)); // Vermelho (Leste)
		}
		else
		{
			if (start_x > 0 && start_x < M_PI)
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_south)); // Amarelo (Sul)
			else
				my_mlx_pixel_put(i, y, calc_pixel_texture(aux, y, end_y, &init_cub()->img_north)); // Branco (Norte)
		}
		y++;
	}
	while (y < HEIGHT)
		my_mlx_pixel_put(i, y++, convert_to_hex(init_cub()->data.floor_color));

}

void render_player(int color)
{
	draw_player(init_cub()->player.x, init_cub()->player.y, color);
}

void	render_frame(void)
{
	if (DEBUG_MODE)
	{
		new_render_map();
		render_player(0x0000FF);
	}
	clean_window();
	double fraction = M_PI / 3 / (WIDTH);
    double start_x = init_cub()->player.angle - M_PI / 6;
    int i = 0;

    while(i < (WIDTH))
    {
        draw_line(start_x, i);
        start_x += fraction;
		if (start_x > 2 * M_PI)
			start_x -= 2 * M_PI;
		if (start_x < 0)
			start_x += 2 * M_PI;
        i++;
    }
	mlx_put_image_to_window(init_cub()->mlx.mlx, init_cub()->mlx.win, init_cub()->mlx.img, 0, 0);
}
