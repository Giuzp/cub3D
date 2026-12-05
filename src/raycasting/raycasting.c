/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 21:40:49 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/04 21:41:02 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Renders the background and wall columns, then displays the frame
 *
 * @param[in,out]	conf	Game state, frame, textures and discovery grid
 */
void	render_game(t_config *conf)
{
	t_column	column;
	int			x;

	draw_background(conf);
	column = (t_column){0};
	x = 0;
	while (x < conf->mlx.frame.width)
	{
		calculate_dist(conf, &column, x);
		draw_column(conf, x, column);
		x++;
	}
	mlx_put_image_to_window(conf->mlx.mlx,
		conf->mlx.win, conf->mlx.frame.img, 0, 0);
}
