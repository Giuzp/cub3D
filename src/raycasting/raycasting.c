/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 14:57:05 by dcresce           #+#    #+#             */
/*   Updated: 2026/11/27 14:57:05 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void render_game(t_config *conf)
{
    t_column    column;
    int         x;

    draw_background(conf);
    x = 0;
    while (x < conf->mlx.frame.width)
    {
        column = raycasting(conf, x); //---> a mettre la fonction de raycasting
        draw_column(conf, x, column);
        x++;
    }
    mlx_put_image_to_window(conf->mlx.mlx,
        conf->mlx.win, conf->mlx.frame.img, 0, 0);
}

/*
void render_game(t_config *conf)
{
    t_column    column;
    int         x;

    draw_background(conf);
    column.texture_id = E_NO;
    x = 0;
    while (x < conf->mlx.frame.width)
    {
        column.distance = 1.0 + (double)x / 400;
        column.wall_x = (double)(x % 400) / 400;
        draw_column(conf, x, column);
        x++;
    }
    mlx_put_image_to_window(conf->mlx.mlx,
        conf->mlx.win, conf->mlx.frame.img, 0, 0);
}
*/