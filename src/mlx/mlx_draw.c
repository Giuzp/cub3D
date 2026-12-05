/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_draw.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 19:18:08 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/04 19:18:23 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	draw_player_row(t_config *conf, int y);

/**
 * @brief	Writes a pixel into an image, ignoring out-of-bounds coordinates
 *
 * @param[in,out]	frame	Destination image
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
 * @brief	Draws a filled square into an image
 *
 * @param[in,out]	img	Destination image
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
 * @brief	Draws a filled triangle pointing in the player's viewing direction
 *
 * @param[in,out]	conf	Configuration containing the player and frame
 */
void	draw_player_marker(t_config *conf)
{
	int	y;

	y = -20;
	while (y <= 20)
	{
		draw_player_row(conf, y);
		y++;
	}
}

/**
 * @brief	Fills one row of the player triangle using local direction axes
 *
 * @param[in,out]	conf	Configuration containing the player and frame
 * @param[in]	y		Row relative to the center of the marker
 */
static void	draw_player_row(t_config *conf, int y)
{
	int		x;
	double	forward;
	double	sideways;

	x = -20;
	while (x <= 20)
	{
		forward = x * conf->p.dir.x + y * conf->p.dir.y;
		sideways = -x * conf->p.dir.y + y * conf->p.dir.x;
		if (forward >= -ceil(0.2 * TS) && forward <= 20
			&& fabs(sideways) <= (20 - forward)
			* 15 / (20 + ceil(0.2 * TS)))
			put_pixel(&conf->mlx.frame,
				conf->mp.offset_x + conf->mp.width / 2 + x,
				conf->mp.offset_y + conf->mp.height / 2 + y, 0x00FF0000);
		x++;
	}
}
