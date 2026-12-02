/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:53:08 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/01 11:53:08 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	check_chars_and_pos(char **map, t_player *p);
static void	update_player(t_player *p, int *i_j, char player);
static void	flood_fill(char **map, int x, int y);

/**
 * @brief	Validates map shape and content
 * 
 * @param[in]	map		An array representing the map to validate
 * @param[out]	p		Player whose position and direction are set
 */
void	validate_map(char **map, t_player *p)
{
	char	**flood;
	int		check_x;
	int		check_y;

	check_chars_and_pos(map, p);
	flood = dup_array(map);
	flood_fill(flood, p->pos.x, p->pos.y);
	check_x = 0;
	check_y = 0;
	while (check_for_missing_spots(flood, &check_x, &check_y))
		flood_fill(flood, check_x, check_y);
	free_split(flood);
}

/**
 * @brief	Checks for the chars used in the map and the player position
 * 
 * @param[in]	map		An array representing the map to validate
 * @param[out]	p		Player whose position and direction are set
 */
static void	check_chars_and_pos(char **map, t_player *p)
{
	int		i_j[2];
	bool	p_exists;

	p_exists = false;
	i_j[0] = -1;
	while (map[++(i_j[0])])
	{
		i_j[1] = -1;
		while (map[i_j[0]][++(i_j[1])])
		{
			count_walkable_tiles(map, i_j[0], i_j[1]);
			if (!ft_strchr("01NSWE ", map[i_j[0]][i_j[1]]))
				clean_exit(E_CHAR_UN, CHAR_UN, NULL, NULL);
			if (ft_strchr("NSWE", map[i_j[0]][i_j[1]]))
			{
				if (p_exists)
					clean_exit(E_MULT_P, MULT_P, NULL, NULL);
				update_player(p, i_j, map[i_j[0]][i_j[1]]);
				map[i_j[0]][i_j[1]] = '0';
				p_exists = true;
			}
		}
	}
	if (!p_exists)
		clean_exit(E_NO_P, NO_P, NULL, NULL);
}

/**
 * @brief	Sets the player cell and unit direction from the spawn character
 *
 * @param[out]	p		Player whose position and direction are set
 * @param[in]	i_j		Map indices: row at index 0, column at index 1
 * @param[in]	player	Spawn character: N, S, E or W
 */
static void	update_player(t_player *p, int *i_j, char player)
{
	p->pos.x = i_j[1];
	p->pos.y = i_j[0];
	if (player == 'N')
	{
		p->dir.x = 0.0;
		p->dir.y = -1.0;
	}
	else if (player == 'S')
	{
		p->dir.x = 0.0;
		p->dir.y = 1.0;
	}
	else if (player == 'E')
	{
		p->dir.x = 1.0;
		p->dir.y = 0.0;
	}
	else if (player == 'W')
	{
		p->dir.x = -1.0;
		p->dir.y = 0.0;
	}
}

/**
 * @brief	Flood fill algorithm to check the map enclosure
 * 
 * @param[in]	map	The map to check
 * @param[in]	x	Start x position
 * @param[in]	y	Start y position
 * 
 * Recursively visits the four neighboring cells, stopping at walls or
 * visited cells. Exits with an error if it reaches a space or goes
 * outside the map. Disconnected areas are not checked by this call.
 */
static void	flood_fill(char **map, int x, int y)
{
	if (y < 0 || y >= count_lines(map))
		clean_exit(E_OPEN_MAP, OPEN_MAP, NULL, NULL);
	if (x < 0 || x >= (int)ft_strlen(map[y]))
		clean_exit(E_OPEN_MAP, OPEN_MAP, NULL, NULL);
	if ((map[y][x] == 'f') || map[y][x] == '1')
		return ;
	if (ft_strchr("NSWE0", map[y][x]))
		map[y][x] = 'f';
	if (map[y][x] == ' ')
		clean_exit(E_HOLE_MAP, HOLE_MAP, NULL, NULL);
	flood_fill(map, x + 1, y);
	flood_fill(map, x - 1, y);
	flood_fill(map, x, y + 1);
	flood_fill(map, x, y - 1);
}
