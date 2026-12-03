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
 * @brief	Stores the map layout in an array
 * 
 * @param[in]	fd	File descriptor of the .cub map file
 * @return		A newly allocated char array with the map layout
 * 
 * The caller is responsible for freeing the returned array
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
 * @brief	Stores the map in one string
 * 
 * @param[in]	fd	File descriptor of the .cub map file
 * @return		A newly allocated string with the map
 * 
 * The caller is responsible for freeing the returned string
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
 * @brief	Checks if in the map there is an empty line
 * 
 * @param[in]	map_ol	The map on one line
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
