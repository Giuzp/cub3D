/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dda.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:41:57 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/03 18:42:12 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static bool	is_inside_map(char **map, int x, int y);

/**
 * @brief	Runs the DDA to find the first wall to hit
 * 
 * @param[in]	conf	config struct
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
		reveal_tile(conf, ray->map_x, ray->map_y);
		if (!is_inside_map(conf->map, ray->map_x, ray->map_y))
			clean_exit(E_OPEN_MAP, OPEN_MAP, conf, NULL);
		if (conf->map[ray->map_y][ray->map_x] == '1')
			return ;
	}
}

/**
 * @brief	Checks if the cell is inside the map
 * 
 * @param[in]	map	the map of the game
 * @param[in]	x	x coordinate of the cell
 * @param[in]	y	y coordinate of the cell
 * @return		True if the cell exists and is not a void space
 */
static bool	is_inside_map(char **map, int x, int y)
{
	if (x < 0 || y < 0)
		return (false);
	if (y >= count_lines(map))
		return (false);
	if (x >= (int)ft_strlen(map[y]))
		return (false);
	if (map[y][x] == ' ')
		return (false);
	return (true);
}
