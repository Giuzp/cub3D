/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_keys.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 22:07:00 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/02 22:07:00 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Records held keys and handles exit and minimap controls
 *
 * @param[in]	k		Key code received from mlx
 * @param[in,out]	conf	Config struct with the game state
 * @return		0
 */
int	key_press(int k, t_config *conf)
{
	if (k == ESC)
		close_window(conf);
	if (k == KEY_M)
		conf->mp.enabled = !conf->mp.enabled;
	if (!conf->mp.enabled)
	{
		if (k == KW)
			conf->keys.forward = true;
		if (k == KS)
			conf->keys.backward = true;
		if (k == KA)
			conf->keys.strafe_left = true;
		if (k == KD)
			conf->keys.strafe_right = true;
		if (k == LT)
			conf->keys.turn_left = true;
		if (k == RT)
			conf->keys.turn_right = true;
	}
	return (0);
}

/**
 * @brief	Clears the held state of released movement and rotation keys
 *
 * @param[in]	k		Key code received from mlx
 * @param[in,out]	conf	Config struct with the game state
 * @return		0
 */
int	key_release(int k, t_config *conf)
{
	if (k == KW)
		conf->keys.forward = false;
	if (k == KS)
		conf->keys.backward = false;
	if (k == KA)
		conf->keys.strafe_left = false;
	if (k == KD)
		conf->keys.strafe_right = false;
	if (k == LT)
		conf->keys.turn_left = false;
	if (k == RT)
		conf->keys.turn_right = false;
	return (0);
}

/**
 * @brief	Clears held keys when the window loses focus
 *
 * @param[in,out]	conf	Config struct containing the key states
 * @return		0
 */
int	focus_out(t_config *conf)
{
	ft_bzero(&conf->keys, sizeof(conf->keys));
	return (0);
}

/**
 * @brief	Stops the mlx event loop
 *
 * @param[in,out]	conf	Config struct with the mlx connection
 * @return		0
 */
int	close_window(t_config *conf)
{
	mlx_loop_end(conf->mlx.mlx);
	return (0);
}
