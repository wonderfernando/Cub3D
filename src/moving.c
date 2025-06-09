/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moving.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgouveia <cgouveia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/06 11:55:32 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 16:36:33 by cgouveia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void move_up(float cos_angle, float sin_angle, int speed)
{
    init_cub()->player.x += cos_angle * speed;
    init_cub()->player.y += sin_angle * speed;
}

void move_down(float cos_angle, float sin_angle, int speed)
{
    init_cub()->player.x -= cos_angle * speed;
    init_cub()->player.y -= sin_angle * speed;
}

void move_left(float cos_angle, float sin_angle, int speed)
{
    init_cub()->player.x += sin_angle * speed;
    init_cub()->player.y -= cos_angle * speed;
}

void move_right(float cos_angle, float sin_angle, int speed)
{
    init_cub()->player.x -= cos_angle * speed;
    init_cub()->player.y -= sin_angle * speed;
}