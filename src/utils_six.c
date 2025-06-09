/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils_six.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: ferda-si <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/06/09 16:34:27 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 16:35:44 by ferda-si         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

void	print_dados(void)
{
	int	i;

	print_cub();
	printf("Largura: %d\n", init_cub()->map.width);
	printf("Altura: %d\n", init_cub()->map.height);
	i = 0;
	while (init_cub()->map.map[i] != NULL)
	{
		printf("%s\n", init_cub()->map.map[i]);
		i++;
	}
}

void	init_map_dados(int ac, char **av)
{
	init_cub()->data.fd = -1;
	init_rgb();
	verfiy(ac, av);
	verfiy_interior(av);
}
