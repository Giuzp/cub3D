/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   clean_exit.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 21:49:19 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/04 21:49:19 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"
#include <string.h>

void	destroy_textures(t_mlx *mlx);

/**
 * @brief	Cleans the config and exit code structs and exits with the correct
 * 			message and exit code
 *
 * @param[in]	err			The exit code
 * @param[in]	msg			The message to display in the terminal
 * @param[in]	conf		The config to free
 * @param[in]	exit_code	The exit code struct to free
 */
void	clean_exit(t_error err, char *msg, t_config *conf,
		t_exit_code *exit_code)
{
	int		error_code;
	char	*tmp_msg;

	tmp_msg = msg;
	error_code = err;
	printf("%s\n", tmp_msg);
	if (exit_code)
		free(exit_code);
	if (conf)
		clean_config(conf);
	exit(error_code);
}

/**
 * @brief	Cleans the config struct
 *
 * @param[in]	config	Config struct to free
 */
void	clean_config(t_config *config)
{
	if (!config)
		return ;
	clean_mlx(&config->mlx);
	if (config->map)
		free_split(config->map);
	free(config->map_w);
	clean_minimap(&config->mp);
	free_and_null(&config->path_no);
	free_and_null(&config->path_so);
	free_and_null(&config->path_we);
	free_and_null(&config->path_ea);
	free(config);
}

/**
 * @brief	Destroys MiniLibX resources and clears connection and frame fields
 *
 * @param[in,out]	mlx	Mlx struct to free
 */
void	clean_mlx(t_mlx *mlx)
{
	if (!mlx->mlx)
		return ;
	if (mlx->frame.img)
		mlx_destroy_image(mlx->mlx, mlx->frame.img);
	destroy_textures(mlx);
	ft_bzero(&mlx->frame, sizeof(mlx->frame));
	if (mlx->win)
		mlx_destroy_window(mlx->mlx, mlx->win);
	mlx->win = NULL;
	mlx_destroy_display(mlx->mlx);
	free(mlx->mlx);
	mlx->mlx = NULL;
}

/**
 * @brief	Frees discovery and minimap buffers without freeing the struct
 *
 * @param[in]	mp	Minimap to free
 */
void	clean_minimap(t_minimap *mp)
{
	if (!mp)
		return ;
	if (mp->discovered)
		free_split(mp->discovered);
	if (mp->minimap)
		free_split(mp->minimap);
}

/**
 * @brief	Destroys loaded wall texture images and clears their metadata
 *
 * @param[in,out]	mlx	Initialized MiniLibX connection and texture slots
 */
void	destroy_textures(t_mlx *mlx)
{
	int	i;

	i = 0;
	while (i < 4)
	{
		if (mlx->textures[i].img)
			mlx_destroy_image(mlx->mlx, mlx->textures[i].img);
		ft_bzero(&mlx->textures[i], sizeof(t_image));
		i++;
	}
}
