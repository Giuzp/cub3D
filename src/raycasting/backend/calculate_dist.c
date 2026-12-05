/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   calculate_dist.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 20:15:51 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/02 20:22:26 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	init_ray(t_config *conf, t_ray *ray, int i);
static void	init_side_dist(t_config *conf, t_ray *ray);
static void	get_wall_face(t_ray *ray, t_column *col);

/**
 * @brief	Calculates a wall hit and reveals tiles traversed by the ray
 *
 * @param[in,out]	conf	Player, map, viewport and discovery grid
 * @param[out]	col		Column struct to fill
 * @param[in]	i		the column to calculate
 */
void	calculate_dist(t_config *conf, t_column *col, int i)
{
	t_ray	ray;

	ray = (t_ray){0};
	init_ray(conf, &ray, i);
	init_side_dist(conf, &ray);
	run_dda(conf, &ray);
	if (ray.side == 0)
		col->distance = ray.side_dist_x - ray.delta_dist_x;
	else
		col->distance = ray.side_dist_y - ray.delta_dist_y;
	get_wall_face(&ray, col);
	if (ray.side == 0)
		col->wall_x = conf->p.pos.y + col->distance * ray.dir.y;
	else
		col->wall_x = conf->p.pos.x + col->distance * ray.dir.x;
	col->wall_x -= floor(col->wall_x);
}

/**
 * @brief	Initialize the ray struct for the DDA
 *
 * @param[in,out]	conf	Player, map, viewport and discovery grid
 * @param[out]	ray		the ray structure
 * @param[in]	i		the column of the screen
 */
static void	init_ray(t_config *conf, t_ray *ray, int i)
{
	double	camera_x;

	camera_x = 2.0 * i / conf->mlx.width - 1.0;
	ray->dir.x = conf->p.dir.x + conf->p.plane.x * camera_x;
	ray->dir.y = conf->p.dir.y + conf->p.plane.y * camera_x;
	ray->map_x = (int)floor(conf->p.pos.x);
	ray->map_y = (int)floor(conf->p.pos.y);
	if (ray->dir.x == 0.0)
		ray->delta_dist_x = INFINITY;
	else
		ray->delta_dist_x = fabs(1.0 / ray->dir.x);
	if (ray->dir.y == 0.0)
		ray->delta_dist_y = INFINITY;
	else
		ray->delta_dist_y = fabs(1.0 / ray->dir.y);
	if (ray->dir.x < 0.0)
		ray->step_x = -1;
	else
		ray->step_x = 1;
	if (ray->dir.y < 0.0)
		ray->step_y = -1;
	else
		ray->step_y = 1;
}

/**
 * @brief	Sets the ray distances to the first X and Y grid boundaries
 *
 * @param[in]	conf	Config containing the player position
 * @param[in,out]	ray	Initialized ray whose side distances are set
 */
static void	init_side_dist(t_config *conf, t_ray *ray)
{
	if (ray->dir.x == 0.0)
		ray->side_dist_x = INFINITY;
	else if (ray->step_x < 0)
		ray->side_dist_x = (conf->p.pos.x - ray->map_x)
			* ray->delta_dist_x;
	else
		ray->side_dist_x = (ray->map_x + 1.0 - conf->p.pos.x)
			* ray->delta_dist_x;
	if (ray->dir.y == 0.0)
		ray->side_dist_y = INFINITY;
	else if (ray->step_y < 0)
		ray->side_dist_y = (conf->p.pos.y - ray->map_y)
			* ray->delta_dist_y;
	else
		ray->side_dist_y = (ray->map_y + 1.0 - conf->p.pos.y)
			* ray->delta_dist_y;
}

/**
 * @brief	Selects the wall texture from the hit axis and ray direction
 *
 * @param[in]	ray	Ray state after hitting a wall
 * @param[out]	col	Column whose texture ID is set
 */
static void	get_wall_face(t_ray *ray, t_column *col)
{
	if (ray->side == 0)
	{
		if (ray->dir.x > 0.0)
			col->texture_id = E_WE;
		else
			col->texture_id = E_EA;
	}
	else
	{
		if (ray->dir.y > 0.0)
			col->texture_id = E_NO;
		else
			col->texture_id = E_SO;
	}
}
