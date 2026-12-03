/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_draw.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 20:24:30 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/03 20:24:30 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Draws a pixel to the window
 * 
 * @param[in]	frame	Window where the pixel has to be drawn
 * @param[in]	x		X coordinate of the pixel
 * @param[in]	y		Y coordinate of the pixel
 * @param[in]	color	Color of the pixel
 */
void	put_pixel(t_image *frame, int x, int y, int color)
{
	char	*pixel;

	if (x < 0 || y < 0 || x >= frame->width || y >= frame->height)
		return ;
	pixel = frame->addr + (y * frame->line_len) + (x * (frame->bpp / 8));
	*(unsigned int *)pixel = color;
}

/**
 * @brief	Draws a square to the window
 * 
 * @param[in]	img		Window where the pixel has to be drawn
 * @param[in]	pos		Coordinates of the square
 * @param[in]	size	Dimension of the square
 * @param[in]	color	Color of the square	
 */
void	draw_square(t_image *img, int *pos, int size, int color)
{
	int	i;
	int	j;

	i = 0;
	while (i < size)
	{
		j = 0;
		while (j < size)
		{
			put_pixel(img, pos[0] + j, pos[1] + i, color);
			j++;
		}
		i++;
	}
}

/**
 * @brief	Draws a thick line showing the player's direction on the minimap
 *
 * @param[in,out]	conf	Configuration containing the player and frame
 */
void	draw_player_direction(t_config *conf)
{
	int		pos[2];
	int		i;
	int		cx;
	int		cy;

	cx = conf->mlx.width / 2;
	cy = conf->mlx.height / 2;
	i = 0;
	while (i <= 40)
	{
		pos[0] = (int)(cx + conf->p.dir.x * i) - 1;
		pos[1] = (int)(cy + conf->p.dir.y * i) - 1;
		draw_square(&conf->mlx.frame, pos, 3, 0x00FF0000);
		i++;
	}
}
