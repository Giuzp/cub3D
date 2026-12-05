/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_loop.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:58:59 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/02 22:02:26 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	handle_inputs(t_config *conf);

/**
 * @brief	Updates inputs and renders the game or the enabled minimap
 *
 * @param[in,out]	conf	Config struct with the minimap state
 * @return		0
 */
int	render_frame(t_config *conf)
{
	static bool	mp_rendered = false;

	handle_inputs(conf);
	if (conf->mp.enabled)
	{
		if (!mp_rendered)
		{
			render_minimap(conf);
			mp_rendered = true;
		}
	}
	else
	{
		mp_rendered = false;
		render_game(conf);
	}
	return (0);
}

/**
 * @brief	Applies elapsed movement in steps of at most 0.05 seconds
 *
 * @param[in,out]	conf	Config struct with timing, input and player states
 */
static void	handle_inputs(t_config *conf)
{
	double		now;
	double		dt;

	now = time_seconds();
	dt = now - conf->last_time;
	conf->last_time = now;
	if (dt < 0.0)
		dt = 0.0;
	if (conf->mp.enabled)
		return ;
	while (dt > 0.05)
	{
		check_movement(conf, 0.05);
		dt -= 0.05;
	}
	if (dt > 0.0)
		check_movement(conf, dt);
}
