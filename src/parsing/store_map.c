/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   store_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 13:16:28 by dcresce           #+#    #+#             */
/*   Updated: 2026/11/27 14:17:54 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

static char	*get_map_in_one_string(int fd, t_config *conf);
static void	check_for_empty_lines(char *map_ol, t_config *conf);

/**
 * @brief	Reads the remaining scene lines into a map array
 *
 * @param[in]	fd	Scene descriptor at the map section; closed while reading
 * @param[in,out]	conf	Configuration to release on failure
 * @return		Allocated, NULL-terminated map array; exits on failure
 *
 * The caller owns the returned array and must release it with free_split().
 */
char	**store_map(int fd, t_config *conf)
{
	char	**map;
	char	*map_one_liner;
	char	*temp;

	temp = get_map_in_one_string(fd, conf);
	if (!temp)
		clean_exit(E_MALLOC, MALLOC, conf, NULL);
	map_one_liner = ft_strtrim(temp, "\n");
	free(temp);
	if (!map_one_liner)
		clean_exit(E_MALLOC, MALLOC, conf, NULL);
	temp = NULL;
	check_for_empty_lines(map_one_liner, conf);
	map = ft_split(map_one_liner, '\n');
	free(map_one_liner);
	if (!map)
		clean_exit(E_MALLOC, MALLOC, conf, NULL);
	map_one_liner = NULL;
	return (map);
}

/**
 * @brief	Joins the remaining map lines and closes the scene descriptor
 *
 * @param[in]	fd	Scene descriptor at the map section; closed by this function
 * @param[in,out]	conf	Configuration to release if no map is found
 * @return		Allocated map string, or NULL if joining fails
 *
 * The caller must free the returned string. Exits if no line is available.
 */
static char	*get_map_in_one_string(int fd, t_config *conf)
{
	char	*temp;
	char	*line;
	char	*new_line;

	new_line = gnl(fd);
	if (!new_line)
	{
		close(fd);
		clean_exit(E_NO_MAP, NO_MAP, conf, NULL);
	}
	line = new_line;
	new_line = gnl(fd);
	while (new_line)
	{
		temp = line;
		line = ft_strjoin(temp, new_line);
		free(temp);
		temp = NULL;
		if (!line)
			return (close(fd), free(new_line), free(line), free(temp), NULL);
		free(new_line);
		new_line = NULL;
		new_line = gnl(fd);
	}
	return (close(fd), free(new_line), line);
}

/**
 * @brief	Rejects consecutive newlines inside the trimmed map string
 *
 * @param[in]	map_ol	Map string; freed before exiting on an empty line
 * @param[in,out]	conf	Configuration to release on failure
 */
static void	check_for_empty_lines(char *map_ol, t_config *conf)
{
	int	i;

	i = 0;
	while (map_ol[i])
	{
		if (map_ol[i] == '\n')
		{
			if (i < (int)ft_strlen(map_ol))
			{
				if (map_ol[i + 1] == '\n')
				{
					free(map_ol);
					clean_exit(E_EMPTY_L, EMPTY_L, conf, NULL);
				}
			}
		}
		i++;
	}
}
