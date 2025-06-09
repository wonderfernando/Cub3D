/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   moves.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: cgouveia <cgouveia@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/05/26 14:55:16 by ferda-si          #+#    #+#             */
/*   Updated: 2025/06/09 15:46:17 by cgouveia         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

int	proporcao(int start, int y, int end, int height)
{
	int	t_y;

	if (end == 0)
		return (0);
	t_y = (int)((y - start) * height / (end - start));
	if (t_y > height)
		t_y = height - 1;
	return (t_y);
}

void	aux_init_texture(void)
{
	void	*img_w;
	char	*addr_w;
	void	*img_e;
	char	*addr_e;

	img_w = mlx_xpm_file_to_image(init_cub()->mlx.mlx, \
		init_cub()->data.west, &init_cub()->img_west.width, \
		&init_cub()->img_west.height);
	init_cub()->img_west.img = img_w;
	addr_w = mlx_get_data_addr(init_cub() \
	->img_west.img, &init_cub()->img_west.bits_per_pixel, \
		&init_cub()->img_west.line_length, &init_cub()->img_west.endian);
	init_cub()->img_west.addr = addr_w;
	img_e = mlx_xpm_file_to_image(init_cub \
		()->mlx.mlx, init_cub()->data.east, &init_cub()-> \
		img_east.width, &init_cub()->img_east.height);
	init_cub()->img_east.img = img_e;
	addr_e = mlx_get_data_addr(init_cub()->img_east.img, \
		&init_cub()->img_east.bits_per_pixel, \
		&init_cub()->img_east.line_length, &init_cub()->img_east.endian);
	init_cub()->img_east.addr = addr_e;
}

void	init_texture(void)
{
	void	*img_n;
	char	*addr_n;
	void	*img_s;
	char	*addr_s;

	img_n = mlx_xpm_file_to_image(init_cub()-> \
		mlx.mlx, init_cub()->data.north, \
		&init_cub()->img_north.width, &init_cub()->img_north.height);
	init_cub()->img_north.img = img_n;
	addr_n = mlx_get_data_addr(init_cub()->img_north.img, \
		&init_cub()->img_north.bits_per_pixel, &init_cub()-> \
		img_north.line_length, &init_cub()->img_north.endian);
	init_cub()->img_north.addr = addr_n;
	img_s = mlx_xpm_file_to_image(init_cub()->mlx.mlx, \
		init_cub()->data.south, &init_cub()-> \
		img_south.width, &init_cub()->img_south.height);
	init_cub()->img_south.img = img_s;
	addr_s = mlx_get_data_addr \
	(init_cub()->img_south.img, &init_cub()->img_south.bits_per_pixel, \
		&init_cub()->img_south.line_length, &init_cub()->img_south.endian);
	init_cub()->img_south.addr = addr_s;
	aux_init_texture();
}

void	free_texture(void)
{
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_east.img);
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_west.img);
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_south.img);
	mlx_destroy_image(init_cub()->mlx.mlx, init_cub()->img_north.img);
}

int	get_texture_pixel(t_img *texture, int x, int y)
{
	char	*pixel;
	int		color;

	if (x < 0 || x >= texture->width || y < 0 || y >= texture->height)
		return (0);
	if (!texture->addr)
		return (0);
	pixel = texture->addr + (y * texture->line_length + x * \
		(texture->bits_per_pixel / 8));
	color = *(int *)pixel;
	return (color);
}
