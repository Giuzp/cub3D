/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:06:51 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/05 12:06:51 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	generate_minimap_buffer(t_config *conf, t_vec2 *pos);
static void	draw_minimap(t_config *conf);
static void	draw_minimap_border(t_config *conf);
static void	draw_outline(t_image *img, int *pos, int *size, int color);

/**
 * @brief	Renders the minimap in the window
 *
 * @param[in,out]	conf	cub3D configuration struct
 */
void	render_minimap(t_config *conf)
{
	conf->mp.width = conf->mlx.width * MP_PERCENT / 100;
	conf->mp.height = conf->mlx.height * MP_PERCENT / 100;
	conf->mp.offset_x = (conf->mlx.width - conf->mp.width) / 2;
	conf->mp.offset_y = (conf->mlx.height - conf->mp.height) / 2;
	conf->mp.minimap = init_minimap(conf->mp.width, conf->mp.height);
	if (!conf->mp.minimap)
		clean_exit(E_MALLOC, MALLOC, conf, NULL);
	generate_minimap_buffer(conf, &conf->p.pos);
	draw_minimap(conf);
	mlx_put_image_to_window(conf->mlx.mlx, conf->mlx.win,
		conf->mlx.frame.img, 0, 0);
	free_split(conf->mp.minimap);
	conf->mp.minimap = NULL;
}

/**
 * @brief	Fills the minimap buffer
 *
 * @param[in,out]	conf	Conf struct with minimap structure and sizes
 * @param[in]	pos		Player position used to center the minimap
 */
static void	generate_minimap_buffer(t_config *conf, t_vec2 *pos)
{
	int	x;
	int	y;
	int	map_x;
	int	map_y;
	int	map_size[2];

	map_size[0] = count_lines(conf->map);
	y = -1;
	while (++y < conf->mp.height)
	{
		map_y = (int)floor(pos->y + (double)(y - conf->mp.height / 2) / TS);
		map_size[1] = 0;
		if (map_y >= 0 && map_y < map_size[0])
			map_size[1] = (int)ft_strlen(conf->map[map_y]);
		x = -1;
		while (++x < conf->mp.width)
		{
			map_x = (int)floor(pos->x + (double)(x - conf->mp.width / 2) / TS);
			if (map_x < 0 || map_y < 0 || map_y >= map_size[0]
				|| map_x >= map_size[1] || !conf->mp.discovered[map_y][map_x])
				conf->mp.minimap[y][x] = ' ';
			else
				conf->mp.minimap[y][x] = conf->map[map_y][map_x];
		}
	}
}

/**
 * @brief	Draws the minimap buffer, border and player marker into the frame
 *
 * @param[in,out]	conf	Config struct with minimap buffer and window dimension
 */
static void	draw_minimap(t_config *conf)
{
	int	x;
	int	y;

	y = -1;
	while (conf->mp.minimap[++y])
	{
		x = -1;
		while (conf->mp.minimap[y][++x])
		{
			if (conf->mp.minimap[y][x] == '1')
				put_pixel(&conf->mlx.frame, x + conf->mp.offset_x,
					y + conf->mp.offset_y, 0x00FFF4D7);
			else if (conf->mp.minimap[y][x] == '0')
				put_pixel(&conf->mlx.frame, x + conf->mp.offset_x,
					y + conf->mp.offset_y, rgb_to_color(conf->col_f));
			else
				put_pixel(&conf->mlx.frame, x + conf->mp.offset_x,
					y + conf->mp.offset_y, rgb_to_color(conf->col_c));
		}
	}
	draw_minimap_border(conf);
	draw_player_marker(conf);
}

/**
 * @brief	Draws a contrasting frame outside the minimap
 *
 * @param[in,out]	conf	Configuration containing the minimap and frame
 */
void	draw_minimap_border(t_config *conf)
{
	int	layer;
	int	pos[2];
	int	size[2];
	int	color;

	layer = 0;
	while (++layer <= 6)
	{
		pos[0] = conf->mp.offset_x - layer;
		pos[1] = conf->mp.offset_y - layer;
		size[0] = conf->mp.width + layer * 2;
		size[1] = conf->mp.height + layer * 2;
		color = 0x002B2B2B;
		if (layer == 1)
			color = 0x00EEEEEE;
		draw_outline(&conf->mlx.frame, pos, size, color);
	}
}

/**
 * @brief	Draws a rectangle outline
 *
 * @param[in,out]	img		Image to draw on
 * @param[in]		pos		Top-left coordinates
 * @param[in]		size	Width and height
 * @param[in]		color	Outline color
 */
static void	draw_outline(t_image *img, int *pos, int *size, int color)
{
	int	i;

	i = -1;
	while (++i < size[0])
	{
		put_pixel(img, pos[0] + i, pos[1], color);
		put_pixel(img, pos[0] + i, pos[1] + size[1] - 1, color);
	}
	i = -1;
	while (++i < size[1])
	{
		put_pixel(img, pos[0], pos[1] + i, color);
		put_pixel(img, pos[0] + size[0] - 1, pos[1] + i, color);
	}
}
