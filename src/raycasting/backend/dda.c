/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 21:41:21 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/04 21:41:21 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static bool	is_inside_map(t_config *conf, int x, int y);

/**
 * @brief	Traverses grid cells to the first wall and reveals visited tiles
 * 
 * @param[in,out]	conf	Map, cached dimensions and discovery grid
 * @param[in,out]	ray	Traversal state updated until the first wall hit
 */
void	run_dda(t_config *conf, t_ray *ray)
{
	while (true)
	{
		if (ray->side_dist_x < ray->side_dist_y)
		{
			ray->map_x += ray->step_x;
			ray->side_dist_x += ray->delta_dist_x;
			ray->side = 0;
		}
		else
		{
			ray->map_y += ray->step_y;
			ray->side_dist_y += ray->delta_dist_y;
			ray->side = 1;
		}
		if (!is_inside_map(conf, ray->map_x, ray->map_y))
			clean_exit(E_OPEN_MAP, OPEN_MAP, conf, NULL);
		reveal_tile(conf, ray->map_x, ray->map_y);
		if (conf->map[ray->map_y][ray->map_x] == '1')
			return ;
	}
}

/**
 * @brief	Checks cached row bounds and rejects void spaces
 * 
 * @param[in]	conf	Configuration containing the map and cached dimensions
 * @param[in]	x		Column of the cell
 * @param[in]	y		Row of the cell
 * @return		True if the cell exists and is not a void space
 */
static bool	is_inside_map(t_config *conf, int x, int y)
{
	if (y < 0 || y >= conf->map_h)
		return (false);
	if (x < 0 || x >= conf->map_w[y])
		return (false);
	return (conf->map[y][x] != ' ');
}
