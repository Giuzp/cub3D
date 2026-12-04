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

typedef struct s_projection
{
    double     line_height;
    double     wall_start;
    int     draw_start;
    int     draw_end;
    int     tex_x;
}   t_projection;

void draw_column(t_config *conf, int x, t_column column);
//static void	draw_column(t_config *conf, int i);

/**
 * @brief	Renders one frame of the game
 * 
 * @param[in]	conf	config struct
 */
void render_game(t_config *conf)
{
    t_column column;
    int      x;

    draw_background(conf);
    column.texture_id = E_NO;
    x = 0;
    while (x < conf->mlx.frame.width)
    {
		//column = cast_ray(conf, x)
        column.distance = 1.0 + (double)x / 400;
        column.wall_x = (double)(x % 400) / 400;
        draw_column(conf, x, column);
        x++;
    }
    mlx_put_image_to_window(conf->mlx.mlx,
        conf->mlx.win, conf->mlx.frame.img, 0, 0);
}

/*	int	i;

	i = 0;
	while (i < conf->mlx.width)
	{
		draw_column(conf, i);
		i++;
	}*/

void init_projection(t_projection *proj, t_image *frame,
        t_image *texture, t_column column)
{
    double wall_end;

    proj->line_height = frame->height / column.distance;
    proj->wall_start = (frame->height - proj->line_height) / 2;
    wall_end = proj->wall_start + proj->line_height;
    if (proj->wall_start < 0)
        proj->draw_start = 0;
    else
        proj->draw_start = (int)proj->wall_start;
    if (wall_end > frame->height)
        proj->draw_end = frame->height;
    else
        proj->draw_end = (int)wall_end;
    proj->tex_x = (int)(column.wall_x * texture->width);
}

void draw_column(t_config *conf, int x, t_column column)
{
    t_image         *frame;
    t_image         *texture;
    t_projection    proj;
    int             tex_y;
    int             y;


	if (column.distance < 0.000001)
    	column.distance = 0.000001;
    frame = &conf->mlx.frame;
    texture = &conf->mlx.textures[column.texture_id];
    init_projection(&proj, frame, texture, column);
    y = proj.draw_start;
    while (y < proj.draw_end)
    {
        tex_y = (int)((double)(y - proj.wall_start)
                / proj.line_height * texture->height);
        put_pixel(frame, x, y, get_pixel(texture, proj.tex_x, tex_y));
        y++;
    }
}


/**
 * @brief	Draws one column of the frame
 * 
 * @param[in]	conf	config struct
 * @param[in]	i		column to draw
 *//*
static void	draw_column(t_config *conf, int i)
{
	t_column	*col;

	col = ft_calloc(sizeof(t_column), 1);
	//-------------------------------------
	// CALCULATE COLUMN
	calculate_dist(conf, col, i);
	// END OF CALCULATE COLUMN
	//-------------------------------------

	//-------------------------------------
	// RENDER COLUMN
	render_column(conf, col, i);
	// END OF RENDER COLUMN
	//-------------------------------------
	free(col);
}
*/