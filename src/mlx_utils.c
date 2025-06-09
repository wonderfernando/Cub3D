/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgouveia <cgouveia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:46:08 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 15:24:48 by cgouveia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	get_corner_player(double x, double y)
{
	if (!is_collision_pixel(x, y))
	{
		init_cub()->player.x = x;
		init_cub()->player.y = y;
	}
}

int	is_collision(double x, double y)
{
	int	new_x;
	int	new_y;

	new_x = (int)(x / init_cub()->map.tile_size);
	new_y = (int)(y / init_cub()->map.tile_size);
	if (new_x < 0 || new_y < 0 || new_y >= init_cub()->map.height || \
		new_x >= init_cub()->map.width)
		return (1);
	if (init_cub()->map.map[new_y][new_x] == '1')
		return (1);
	return (0);
}

void	clean_window(void)
{
	int	x;
	int	y;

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

void	init_player2(void)
{
	init_cub()->player.key_up = false;
	init_cub()->player.key_down = false;
	init_cub()->player.key_right = false;
	init_cub()->player.key_left = false;
	init_cub()->player.left_rotate = false;
	init_cub()->player.right_rotate = false;
}

int	calc_pixel_texture(int start, int i, int end, t_img *texture)
{
	double	x;
	int		por;

	por = proporcao(start, i, end, texture->height);
	x = (init_cub()->player.wall_x * texture->width) / \
	init_cub()->map.tile_size;
	if (x > texture->width)
		x = texture->width - 1;
	return (get_texture_pixel(texture, x, por));
}
