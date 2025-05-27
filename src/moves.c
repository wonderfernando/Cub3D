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

int	is_collision(int x, int y)
{
	if (x < 0 || y < 0 || y >= init_cub()->map.height || x >= init_cub()->map.width)
		return (1);
	if (init_cub()->map.map[y][x] == '1')
		return (1);
	return (0);
}


void get_corner_player(int x, int y)
{
	if (!is_collision(x, y))
	{
		init_cub()->map.player_x = x;
		init_cub()->map.player_y = y;
	}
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