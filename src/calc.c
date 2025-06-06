/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <ferda-si@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:02:02 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/06 11:05:43 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double calculate_angle(char oriet)
{
	if (oriet == 'N')
		return (270 * (M_PI / 180));
	else if (oriet == 'S')
		return (90 * (M_PI / 180));
	else if (oriet == 'E')
		return (0);
	else if (oriet == 'W')
		return (180 * (M_PI / 180));
	return (0);
}

double distance(double x, double y)
{
	return sqrt(x * x + y * y);
}

double calc_distance(double x1, double y1, double x2, double y2)
{
	return sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1));
}

// Interseção horizontal
void cast_horizontal(double angle, t_hit *hit)
{
	double y_step, x_step;
	hit->found = 0;
	if (sin(angle) > 0)
		hit->y = floor(init_cub()->player.y / init_cub()->map.tile_size) * init_cub()->map.tile_size + init_cub()->map.tile_size;
	else
		hit->y = floor(init_cub()->player.y / init_cub()->map.tile_size) * init_cub()->map.tile_size - 0.0001;
	hit->x = init_cub()->player.x + (hit->y - init_cub()->player.y) / tan(angle);
	y_step = init_cub()->map.tile_size * (sin(angle) > 0 ? 1 : -1);
	x_step = y_step / tan(angle);
	double ray_x = hit->x;
	double ray_y = hit->y;
	while (!hit->found && in_map_bounds(ray_x, ray_y)) {
		if (is_collision(ray_x, ray_y)) {
			hit->found = 1;
			hit->x = ray_x;
			hit->y = ray_y;
			hit->distance = calc_distance(init_cub()->player.x, init_cub()->player.y, ray_x, ray_y);
		}
		ray_x += x_step;
		ray_y += y_step;
	}
}
// Interseção vertical
void cast_vertical(double angle, t_hit *hit)
{
	double x_step, y_step;
	hit->found = 0;
	if (cos(angle) > 0)
		hit->x = floor(init_cub()->player.x / init_cub()->map.tile_size) * init_cub()->map.tile_size + init_cub()->map.tile_size;
	else
		hit->x = floor(init_cub()->player.x / init_cub()->map.tile_size) * init_cub()->map.tile_size - 0.0001;
	hit->y = init_cub()->player.y + (hit->x - init_cub()->player.x) * tan(angle);
	x_step = init_cub()->map.tile_size * (cos(angle) > 0 ? 1 : -1);
	y_step = x_step * tan(angle);
	double ray_x = hit->x;
	double ray_y = hit->y;
	while (!hit->found && in_map_bounds(ray_x, ray_y)) {
		if (is_collision(ray_x, ray_y)) {
			hit->found = 1;
			hit->x = ray_x;
			hit->y = ray_y;
			hit->distance = calc_distance(init_cub()->player.x, init_cub()->player.y, ray_x, ray_y);
		}
		ray_x += x_step;
		ray_y += y_step;
	}
}
