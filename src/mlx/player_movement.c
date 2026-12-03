/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   player_movement.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:41:05 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/03 18:41:05 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	get_new_pos(t_config *conf, double *x, double *y, double step);
static bool	is_floor(t_config *conf, double x, double y);
static bool	can_walk(t_config *conf, double x, double y);
static void	rotate_vector(t_vec2 *v, double angle);

/**
 * @brief	Applies held movement keys, wall collisions and camera rotation
 *
 * @param[in,out]	conf	Config struct with the player and key states
 * @param[in]	dt		Elapsed time in seconds since the previous frame
 */
void	check_movement(t_config *conf, double dt)
{
	double	step;
	double	angle;
	double	next_x;
	double	next_y;

	step = 3.0 * dt;
	angle = (conf->keys.turn_right - conf->keys.turn_left) * 2.0 * dt;
	get_new_pos(conf, &next_x, &next_y, step);
	if (can_walk(conf, next_x, conf->p.pos.y))
		conf->p.pos.x = next_x;
	if (can_walk(conf, conf->p.pos.x, next_y))
		conf->p.pos.y = next_y;
	reveal_tile(conf, (int)conf->p.pos.x, (int)conf->p.pos.y);
	rotate_vector(&conf->p.dir, angle);
	rotate_vector(&conf->p.plane, angle);
}

/**
 * @brief	Calculates the next position with normalized movement
 *
 * @param[in]	conf	Config struct with the player and key states
 * @param[out]	x		Proposed horizontal position before collision checks
 * @param[out]	y		Proposed vertical position before collision checks
 * @param[in]	step	Distance to move in map units
 */
static void	get_new_pos(t_config *conf, double *x, double *y, double step)
{
	double	forward;
	double	strafe;
	double	dx;
	double	dy;
	double	length;

	forward = conf->keys.forward - conf->keys.backward;
	strafe = conf->keys.strafe_right - conf->keys.strafe_left;
	dx = conf->p.dir.x * forward - conf->p.dir.y * strafe;
	dy = conf->p.dir.y * forward + conf->p.dir.x * strafe;
	length = sqrt(dx * dx + dy * dy);
	if (length > 0.0)
	{
		dx /= length;
		dy /= length;
	}
	*x = conf->p.pos.x + dx * step;
	*y = conf->p.pos.y + dy * step;
}

/**
 * @brief	Checks whether a position is inside a walkable map tile
 *
 * @param[in]	conf	Config struct containing the map
 * @param[in]	x		Horizontal position in map units
 * @param[in]	y		Vertical position in map units
 * @return		true for floor or a spawn tile, false otherwise
 */
static bool	is_floor(t_config *conf, double x, double y)
{
	int	row;
	int	col;

	if (x < 0.0 || y < 0.0)
		return (false);
	row = 0;
	while (conf->map[row] && row < (int)y)
		row++;
	if (!conf->map[row])
		return (false);
	col = (int)x;
	if (col >= (int)ft_strlen(conf->map[row]))
		return (false);
	return (conf->map[row][col] == '0'
		|| ft_strchr("NSEW", conf->map[row][col]) != NULL);
}

/**
 * @brief	Checks the four corners of the player's collision area
 *
 * @param[in]	conf	Config struct containing the map
 * @param[in]	x		Proposed horizontal position in map units
 * @param[in]	y		Proposed vertical position in map units
 * @return		true if all corners are walkable, false otherwise
 */
static bool	can_walk(t_config *conf, double x, double y)
{
	double	r;

	r = 0.2;
	return (is_floor(conf, x - r, y - r)
		&& is_floor(conf, x + r, y - r)
		&& is_floor(conf, x - r, y + r)
		&& is_floor(conf, x + r, y + r));
}

/**
 * @brief	Rotates a vector while preserving its length
 *
 * @param[in,out]	v		Vector to rotate
 * @param[in]	angle	Rotation in radians, positive turns right on the map
 */
static void	rotate_vector(t_vec2 *v, double angle)
{
	double	old_x;
	double	c;
	double	s;

	old_x = v->x;
	c = cos(angle);
	s = sin(angle);
	v->x = old_x * c - v->y * s;
	v->y = old_x * s + v->y * c;
}
