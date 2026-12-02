/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mlx_loop.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 21:58:59 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/02 21:59:53 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	handle_inputs(t_config *conf);

/**
 * @brief	Renders the minimap when it is enabled
 *
 * @param[in]	conf	Config struct with the minimap state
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

static void	handle_inputs(t_config *conf)
{
	double		now;
	double		dt;

	now = time_seconds();
	dt = now - conf->last_time;
	conf->last_time = time_seconds();
	if (dt < 0.0)
		dt = 0.0;
	if (dt > 0.05)
		dt = 0.05;
	if (!conf->mp.enabled)
		check_movement(conf, dt);
}
