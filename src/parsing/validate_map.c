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

static void		check_chars_and_pos(t_config *conf);
static void		update_player(t_player *p, int *i_j, char player);
static t_error	flood_fill(char **map, int x, int y);

/**
 * @brief	Validates map shape and content
 * 
 * @param[in,out]	conf	Configuration owning the map and player
 */
void	validate_map(t_config *conf)
{
	char	**flood;
	int		check_x;
	int		check_y;
	t_error	err;

	check_chars_and_pos(conf);
	flood = dup_array(conf->map);
	if (!flood)
		clean_exit(E_MALLOC, MALLOC, conf, NULL);
	err = flood_fill(flood, conf->p.pos.x, conf->p.pos.y);
	check_x = 0;
	check_y = 0;
	while (!err && check_for_missing_spots(flood, &check_x, &check_y))
		err = flood_fill(flood, check_x, check_y);
	free_split(flood);
	if (err == E_OPEN_MAP)
		clean_exit(err, OPEN_MAP, conf, NULL);
	if (err == E_HOLE_MAP)
		clean_exit(err, HOLE_MAP, conf, NULL);
}

/**
 * @brief	Checks for the chars used in the map and the player position
 * 
 * @param[in,out]	conf	Configuration owning the map and player
 */
static void	check_chars_and_pos(t_config *conf)
{
	int		i_j[2];
	bool	p_exists;

	p_exists = false;
	i_j[0] = -1;
	while (conf->map[++(i_j[0])])
	{
		i_j[1] = -1;
		while (conf->map[i_j[0]][++(i_j[1])])
		{
			count_walkable_tiles(conf, i_j[0], i_j[1]);
			if (!ft_strchr("01NSWE ", conf->map[i_j[0]][i_j[1]]))
				clean_exit(E_CHAR_UN, CHAR_UN, conf, NULL);
			if (ft_strchr("NSWE", conf->map[i_j[0]][i_j[1]]))
			{
				if (p_exists)
					clean_exit(E_MULT_P, MULT_P, conf, NULL);
				update_player(&conf->p, i_j, conf->map[i_j[0]][i_j[1]]);
				conf->map[i_j[0]][i_j[1]] = '0';
				p_exists = true;
			}
		}
	}
	if (!p_exists)
		clean_exit(E_NO_P, NO_P, conf, NULL);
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
 * visited cells. Returns an error if it reaches a space or goes
 * outside the map. Disconnected areas are not checked by this call.
 */
static t_error	flood_fill(char **map, int x, int y)
{
	t_error	err;

	if (y < 0 || y >= count_lines(map))
		return (E_OPEN_MAP);
	if (x < 0 || x >= (int)ft_strlen(map[y]))
		return (E_OPEN_MAP);
	if ((map[y][x] == 'f') || map[y][x] == '1')
		return (0);
	if (ft_strchr("NSWE0", map[y][x]))
		map[y][x] = 'f';
	if (map[y][x] == ' ')
		return (E_HOLE_MAP);
	err = flood_fill(map, x + 1, y);
	if (!err)
		err = flood_fill(map, x - 1, y);
	if (!err)
		err = flood_fill(map, x, y + 1);
	if (!err)
		err = flood_fill(map, x, y - 1);
	return (err);
}
