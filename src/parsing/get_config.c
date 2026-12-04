/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_config.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 21:22:57 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/04 21:24:40 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static int	check_path(char *path);
static int	check_file_bytes(int fd, char *path);
static void	init_map_dimensions(t_config *conf);
static void	init_camera_plane(t_player *p);

/**
 * @brief	Loads and validates a scene, then initializes map and player data
 *
 * @param[in]	map_path	Path to the .cub map file
 * @return		An allocated configuration; exits after cleanup on failure
 *
 * The caller is responsible for freeing the returned configuration
 */
t_config	*get_config(char *map_path)
{
	t_config	*conf;
	int			fd;

	fd = check_path(map_path);
	if (fd < 0)
		clean_exit(E_OPEN, OPEN, NULL, NULL);
	fd = check_file_bytes(fd, map_path);
	conf = read_store_cubfile(fd, map_path);
	conf->map = store_map(fd, conf);
	validate_map(conf);
	init_map_dimensions(conf);
	conf->p.pos.x += 0.5;
	conf->p.pos.y += 0.5;
	init_camera_plane(&conf->p);
	conf->mp.discovered = init_discovered(conf->map);
	if (!conf->mp.discovered)
		clean_exit(E_MALLOC, MALLOC, conf, NULL);
	reveal_tile(conf, (int)conf->p.pos.x, (int)conf->p.pos.y);
	return (conf);
}

/**
 * @brief	Checks the .cub extension and opens the scene for reading
 * 
 * @param[in]	path	The given path to the map
 * @return		A readable file descriptor, or -1 if opening fails
 *
 * Exits if the file extension is missing or invalid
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
 * @brief	Reject embedded NUL bytes and reopen the file for parsing
 * 
 * @param[in]	fd		File descriptor to check and close
 * @param[in]	path	Scene file to reopen after checking
 * @return		File descriptor positioned at the start of the scene
 */
static int	check_file_bytes(int fd, char *path)
{
	char	buffer[4096];
	ssize_t	bytes;

	bytes = read(fd, buffer, sizeof(buffer));
	while (bytes > 0)
	{
		if (ft_memchr(buffer, '\0', (size_t)bytes))
			close_exit_clean(fd, E_NUL, NUL_BYTE, NULL);
		bytes = read(fd, buffer, sizeof(buffer));
	}
	if (bytes < 0)
		close_exit_clean(fd, E_OPEN, OPEN, NULL);
	close(fd);
	fd = open(path, O_RDONLY);
	if (fd < 0)
		clean_exit(E_OPEN, OPEN, NULL, NULL);
	return (fd);
}

/**
 * @brief	Caches the map height and the width of each individual row
 *
 * @param[in,out]	conf	Configuration containing the finalized map
 *
 * Allocates map_w, owned by conf; exits after cleanup on allocation failure
 */
static void	init_map_dimensions(t_config *conf)
{
	int	y;

	conf->map_h = count_lines(conf->map);
	conf->map_w = ft_calloc(conf->map_h, sizeof(int));
	if (!conf->map_w)
		clean_exit(E_MALLOC, MALLOC, conf, NULL);
	y = 0;
	while (y < conf->map_h)
	{
		conf->map_w[y] = ft_strlen(conf->map[y]);
		y++;
	}
}

/**
 * @brief	Initialize the camera plane from the player direction and FOV
 *
 * @param[in,out]	p	Player camera to initialize
 */
static void	init_camera_plane(t_player *p)
{
	double	plane_len;

	plane_len = tan(FOV_DEG * 3.14159265358979323846 / 360.0);
	p->plane.x = -p->dir.y * plane_len;
	p->plane.y = p->dir.x * plane_len;
}
