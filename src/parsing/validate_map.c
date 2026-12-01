/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate_map.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:39:42 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/01 11:41:05 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static void	check_chars_and_pos(char **map, t_vec2 *p_pos, t_vec2 *p_dir);
static void	update_player(t_vec2 *p_pos, t_vec2 *p_dir, int *i_j, char player);
static void	flood_fill(char **map, int x, int y);

/**
 * @brief	Validates map shape and content
 * 
 * @param[in]	map		An array representing the map to validate
 * @param[out]	p_pos	Position of the player in the map
 * @param[out]	p_dir	Direction where the player is looking
 */
void	validate_map(char **map, t_vec2 *p_pos, t_vec2 *p_dir)
{
	char	**flood;
	int		check_x;
	int		check_y;

	check_chars_and_pos(map, p_pos, p_dir);
	flood = dup_array(map);
	flood_fill(flood, p_pos->x, p_pos->y);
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
 * @param[out]	p_pos	Position of the player in the map
 * @param[out]	p_dir	Direction where the player is looking
 */
static void	check_chars_and_pos(char **map, t_vec2 *p_pos, t_vec2 *p_dir)
{
	int		i_j[2];
	bool	p;

	p = false;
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
				if (p)
					clean_exit(E_MULT_P, MULT_P, NULL, NULL);
				update_player(p_pos, p_dir, i_j, map[i_j[0]][i_j[1]]);
				map[i_j[0]][i_j[1]] = '0';
				p = true;
			}
		}
	}
	if (!p)
		clean_exit(E_NO_P, NO_P, NULL, NULL);
}

static void	update_player(t_vec2 *p_pos, t_vec2 *p_dir, int *i_j, char player)
{
	p_pos->x = i_j[1];
	p_pos->y = i_j[0];
	if (player == 'N')
	{
		p_dir->x = 0.0;
		p_dir->y = -1.0;
	}
	else if (player == 'S')
	{
		p_dir->x = 0.0;
		p_dir->y = 1.0;
	}
	else if (player == 'E')
	{
		p_dir->x = 1.0;
		p_dir->y = 0.0;
	}
	else if (player == 'W')
	{
		p_dir->x = -1.0;
		p_dir->y = 0.0;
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
