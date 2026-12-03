/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:32:44 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/03 18:34:45 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Initialize minimap array
 * 
 * @return	The allocated minimap array
 * 
 * The caller is responsible for freeing the returned configuration
 */
char	**init_minimap(int width, int height)
{
	char	**minimap;
	int		y;

	minimap = ft_calloc(height + 1, sizeof(char *));
	if (!minimap)
		return (NULL);
	y = 0;
	while (y < height)
	{
		minimap[y] = ft_calloc(width + 1, sizeof(char));
		if (!minimap[y])
		{
			free_split(minimap);
			return (NULL);
		}
		y++;
	}
	return (minimap);
}

/**
 * @brief	Marks a map tile as discovered if its coordinates are in bounds
 *
 * @param[in,out]	conf	Configuration containing the discovery grid
 * @param[in]	x		Column of the tile to reveal
 * @param[in]	y		Row of the tile to reveal
 */
void	reveal_tile(t_config *conf, int x, int y)
{
	if (y < 0 || y >= count_lines(conf->map))
		return ;
	if (x < 0 || x >= (int)ft_strlen(conf->map[y]))
		return ;
	conf->mp.discovered[y][x] = 1;
}
