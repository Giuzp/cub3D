/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_config.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:34:19 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/01 13:37:28 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static int	check_path(char *path);
static void	init_camera_plane(t_player *p);

/**
 * @brief	Loads the map configuration from a .cub file
 *
 * @param[in]	map_path	Path to the .cub map file
 * @return		A newly allocated configuration on success, NULL on failure
 *
 * The caller is responsible for freeing the returned configuration
 */
t_config	*get_config(char *map_path)
{
	t_config	*conf;
	int			fd;
	char		**map;

	fd = check_path(map_path);
	if (fd < 0)
		clean_exit(E_OPEN, OPEN, NULL, NULL);
	conf = read_store_cubfile(fd, map_path);
	map = store_map(fd);
	validate_map(map, &conf->p);
	conf->p.pos.x += 0.5;
	conf->p.pos.y += 0.5;
	init_camera_plane(&conf->p);
	conf->map = map;
	close(fd);
	return (conf);
}

/**
 * @brief	Check if the given path to the map file is correct
 * 
 * @param[in]	path	The given path to the map
 * @return		The fd of the map file
 * 
 * The fd will be -1 in case of error
 */
static int	check_path(char *path)
{
	char	*ext;
	int		fd;

	ext = ft_strrchr(path, '.');
	if (!ext)
		clean_exit(E_EXT, EXT, NULL, NULL);
	if (ft_strncmp(ext, ".cub", 5))
		clean_exit(E_EXT, EXT, NULL, NULL);
	fd = open(path, O_RDONLY | O_DIRECTORY);
	if (fd >= 0)
	{
		close(fd);
		return (-1);
	}
	fd = open(path, O_RDONLY);
	return (fd);
}

/**
 * @brief	Initialize the camera plane
 * 
 * @param[in]	p	Player struct where the camera player is
 */
static void	init_camera_plane(t_player *p)
{
	double	plane_len;

	plane_len = tan(FOV_DEG * 3.14159265358979323846 / 360.0);
	p->plane.x = -p->dir.y * plane_len;
	p->plane.y = p->dir.x * plane_len;
}
