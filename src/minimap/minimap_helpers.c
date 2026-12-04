/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 21:27:06 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/04 21:28:14 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Allocates a zero-initialized, NULL-terminated minimap buffer
 * 
 * @param[in]	width	Number of columns in each row
 * @param[in]	height	Number of rows
 * @return		The allocated buffer, or NULL on allocation failure
 *
 * The caller must release the buffer with free_split()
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
 * @param[in,out]	conf	Discovery grid and initialized cached map dimensions
 * @param[in]		x		Column of the tile to reveal
 * @param[in]		y		Row of the tile to reveal
 */
void	reveal_tile(t_config *conf, int x, int y)
{
	if (y < 0 || y >= conf->map_h)
		return ;
	if (x < 0 || x >= conf->map_w[y])
		return ;
	conf->mp.discovered[y][x] = 1;
}
