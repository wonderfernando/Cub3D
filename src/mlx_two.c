/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_two.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgouveia <cgouveia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:19:06 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 15:55:00 by cgouveia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	key_press(int keycode)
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
	return (0);
}

int	key_release(int keycode)
{
	if (keycode == CIMA)
		init_cub()->player.key_up = false;
	if (keycode == BAIXO)
		init_cub()->player.key_down = false;
	if (keycode == ESQUERDA)
		init_cub()->player.key_left = false;
	if (keycode == DIREITA)
		init_cub()->player.key_right = false;
	if (keycode == MENUS)
		init_cub()->player.left_rotate = false;
	if (keycode == MAIS)
		init_cub()->player.right_rotate = false;
	return (0);
}

bool	in_map_bounds(double ray_x, double ray_y)
{
	int	new_x;
	int	new_y;

	new_x = (int)(ray_x / init_cub()->map.tile_size);
	new_y = (int)(ray_y / init_cub()->map.tile_size);
	return ((new_x >= 0 && new_x < init_cub()->map.width) \
	&& (new_y >= 0 && new_y < init_cub()->map.height));
}
