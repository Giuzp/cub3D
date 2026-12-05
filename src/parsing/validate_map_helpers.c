/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map_helpers.c                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:29:09 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/03 18:29:15 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Counts the number of lines in an array
 *
 * @param[in]	map	The map of the game (array)
 * @return		Returns the number of lines in int format
 */
int	count_lines(char **map)
{
	int	i;

	i = 0;
	while (map[i])
		i++;
	return (i);
}

/**
 * @brief	Duplicates a given array
 *
 * @param[in]	array	Array to duplicate
 * @return		An allocated deep copy, or NULL on allocation failure
 *
 * The caller is responsible for freeing the returned array
 */
char	**dup_array(char **array)
{
	char	**dup;
	int		len;
	int		i;
	int		j;

	len = count_lines(array);
	dup = ft_calloc(sizeof(char *), len + 1);
	if (!dup)
		return (NULL);
	i = -1;
	while (array[++i])
	{
		j = -1;
		dup[i] = ft_calloc(sizeof(char), ft_strlen(array[i]) + 1);
		if (!dup[i])
		{
			free_split(dup);
			return (NULL);
		}
		while (array[i][++j])
			dup[i][j] = array[i][j];
	}
	return (dup);
}

/**
 * @brief	Finds an unvisited floor cell after a flood fill
 *
 * @param[in]	map	Map containing the visited cells
 * @param[out]	x	X coordinate of the unvisited cell
 * @param[out]	y	Y coordinate of the unvisited cell
 * @return		true if a cell was found, false otherwise
 */
bool	check_for_missing_spots(char **map, int *x, int *y)
{
	int	i;
	int	j;

	i = 0;
	while (map[i])
	{
		j = 0;
		while (map[i][j])
		{
			if (map[i][j] == '0')
				return (*x = j, *y = i, true);
			j++;
		}
		i++;
	}
	return (false);
}

/**
 * @brief	Counts floor and spawn tiles and exits if the limit is exceeded
 *
 * @param[in,out]	conf	Map to inspect and configuration to release on failure
 * @param[in]	i	Tile row
 * @param[in]	j	Tile column
 *
 * The counter is static and accumulates across calls.
 */
void	count_walkable_tiles(t_config *conf, int i, int j)
{
	static int	walkable = 0;

	if (ft_strchr("0NSEW", conf->map[i][j]))
	{
		walkable++;
		if (walkable > MAX_WALKABLE_TILES)
		{
			walkable = 0;
			clean_exit(E_MAP_XXL, MAP_XXL, conf, NULL);
		}
	}
}

/**
 * @brief	Allocates an undiscovered grid matching each map row's length
 *
 * @param[in]	map	Map whose dimensions the discovery grid will match
 * @return		The zero-initialized grid, or NULL on allocation failure
 *
 * The caller is responsible for freeing the returned array
 */
char	**init_discovered(char **map)
{
	char	**discovered;
	int		y;

	discovered = ft_calloc(count_lines(map) + 1, sizeof(char *));
	if (!discovered)
		return (NULL);
	y = 0;
	while (map[y])
	{
		discovered[y] = ft_calloc(ft_strlen(map[y]) + 1, sizeof(char));
		if (!discovered[y])
		{
			free_split(discovered);
			return (NULL);
		}
		y++;
	}
	return (discovered);
}
