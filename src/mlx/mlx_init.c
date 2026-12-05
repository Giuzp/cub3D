/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_init.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 12:11:10 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/05 12:11:39 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Initializes MiniLibX, viewport geometry, camera plane and window
 *
 * @param[in,out]	conf	Config struct with the mlx struct
 */
void	init_mlx(t_config *conf)
{
	t_mlx	*mlx;

	mlx = &conf->mlx;
	mlx->mlx = mlx_init();
	if (!mlx->mlx)
		clean_exit(E_MLX_INIT, MLX_INIT, conf, NULL);
	mlx->width = DEFAULT_W;
	mlx->height = DEFAULT_H;
	//get_monitor_size(mlx);
	init_camera_plane(conf);
	mlx->focal_length = mlx->width
		/ (2.0 * get_plane_length(mlx->width, mlx->height));
	mlx->win = mlx_new_window(mlx->mlx, mlx->width, mlx->height, "cub3D");
	if (!mlx->win)
		clean_exit(E_WIN_FAIL, WIN_FAIL, conf, NULL);
}

/**
 * @brief	Allocates the frame image and retrieves its pixel buffer
 *
 * @param[in,out]	conf	Config struct with the mlx struct
 */
void	init_image(t_config *conf)
{
	t_image	*frame;

	frame = &conf->mlx.frame;
	frame->img = mlx_new_image(conf->mlx.mlx, conf->mlx.width,
			conf->mlx.height);
	if (!frame->img)
		clean_exit(E_IMG_FAIL, IMG_FAIL, conf, NULL);
	frame->addr = mlx_get_data_addr(frame->img, &frame->bpp,
			&frame->line_len, &frame->endian);
	if (!frame->addr)
	{
		mlx_destroy_image(conf->mlx.mlx, frame->img);
		frame->img = NULL;
		clean_exit(E_ADDR_FAIL, ADDR_FAIL, conf, NULL);
	}
	frame->width = conf->mlx.width;
	frame->height = conf->mlx.height;
}

/**
 * @brief	Reads the current wall-clock time in seconds
 *
 * @return		Seconds since the Unix epoch, including microseconds
 */
double	time_seconds(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((double)tv.tv_sec + (double)tv.tv_usec / 1000000.0);
}
