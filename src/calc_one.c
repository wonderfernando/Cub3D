/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calc_one.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgouveia <cgouveia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 14:41:17 by cgouveia          #+#    #+#             */
/*   Updated: 2025/06/09 14:46:30 by cgouveia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

double	calculate_angle(char oriet)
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

double	calc_distance(double x1, double y1, double x2, double y2)
{
	return (sqrt((x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1)));
}
