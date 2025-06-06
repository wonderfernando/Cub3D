/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_two.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:19:06 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/06 12:00:15 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int key_press(int keycode)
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

	return 0;
}

int key_release(int keycode)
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
	return 0;
}
