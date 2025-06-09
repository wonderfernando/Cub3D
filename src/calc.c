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

double	dec_sign(double value)
{
	if (value > 0)
		return (1);
	return (-1);
}

void	aux_horizontal(double angle, t_hit *hit, double *y_step, double *x_step)
{
	hit->found = 0;
	if (sin(angle) > 0)
	{
		hit->y = floor(init_cub()->player.y / init_cub() \
		->map.tile_size) * init_cub()->map.tile_size + \
		init_cub()->map.tile_size;
	}
	else
	{
		hit->y = floor(init_cub()->player.y / init_cub() \
		->map.tile_size) * init_cub()->map.tile_size - 0.0001;
	}
	hit->x = init_cub()->player.x + (hit->y - \
		init_cub()->player.y) / tan(angle);
	*y_step = init_cub()->map.tile_size * dec_sign(sin(angle));
	*x_step = *y_step / tan(angle);
}

// Interseção horizontal
void	cast_horizontal(double angle, t_hit *hit)
{
	double	y_step;
	double	x_step;
	double	ray_x;
	double	ray_y;

	aux_horizontal(angle, hit, &y_step, &x_step);
	ray_x = hit->x;
	ray_y = hit->y;
	while (!hit->found && in_map_bounds(ray_x, ray_y))
	{
		if (is_collision(ray_x, ray_y))
		{
			hit->found = 1;
			hit->x = ray_x;
			hit->y = ray_y;
			hit->distance = calc_distance(init_cub()->player.x, \
			init_cub()->player.y, ray_x, ray_y);
		}
		ray_x += x_step;
		ray_y += y_step;
	}
}

void	aux_vertical(double angle, t_hit *hit, double *x_step, double *y_step)
{
	hit->found = 0;
	if (cos(angle) > 0)
	{
		hit->x = floor(init_cub()->player.x / \
		init_cub()->map.tile_size) * init_cub()->map.tile_size + init_cub() \
		->map.tile_size;
	}
	else
	{
		hit->x = floor(init_cub()->player.x / \
		init_cub()->map.tile_size) * init_cub()->map.tile_size - 0.0001;
	}
	hit->y = init_cub()->player.y + (hit->x - \
		init_cub()->player.x) * tan(angle);
	*x_step = init_cub()->map.tile_size * dec_sign(cos(angle));
	*y_step = *x_step * tan(angle);
}

// Interseção vertical
void	cast_vertical(double angle, t_hit *hit)
{
	double	x_step;
	double	y_step;
	double	ray_x;
	double	ray_y;

	aux_vertical(angle, hit, &x_step, &y_step);
	ray_x = hit->x;
	ray_y = hit->y;
	while (!hit->found && in_map_bounds(ray_x, ray_y))
	{
		if (is_collision(ray_x, ray_y))
		{
			hit->found = 1;
			hit->x = ray_x;
			hit->y = ray_y;
			hit->distance = calc_distance(init_cub()->player.x, \
			init_cub()->player.y, ray_x, ray_y);
		}
		ray_x += x_step;
		ray_y += y_step;
	}
}
