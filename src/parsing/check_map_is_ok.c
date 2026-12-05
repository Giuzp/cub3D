/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   check_map_is_ok.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 22:17:13 by dcresce           #+#    #+#             */
/*   Updated: 2026/11/26 22:17:13 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

void	init_id(t_check_id *id);
int		check_id(char **line, t_check_id *id, int fd);
int		check_flag_id(t_check_id *id, t_exit_code *exit_code);
void	free_line(char *line);

/**
 * @brief	Checks that the first six nonempty lines contain all identifiers
 *
 * @param[in]	fd	Scene descriptor; remains open except on initial read failure
 * @param[out]	exit_code	Error details to fill on failure
 * @return		0 on success, 1 on error
 */
int	check_map_is_ok(int fd, t_exit_code *exit_code)
{
	char		*line;
	t_check_id	id[6];

	init_id(id);
	line = gnl(fd);
	if (!line || line[0] == 1)
	{
		close(fd);
		if (!line)
			exit_code_init(exit_code, E_EMPTY, EMPTY);
		else
			exit_code_init(exit_code, E_WRO_O, WRO_O);
		return (1);
	}
	if (check_id(&line, id, fd))
	{
		free_line(line);
		exit_code_init(exit_code, E_SCENE_W, SCENE_W);
		return (1);
	}
	free_line(line);
	return (check_flag_id(id, exit_code));
}

/**
 * @brief	Initializes the identifier flags to false
 *
 * @param[out]	id	Struct containing the identifier flags
 */
void	init_id(t_check_id *id)
{
	id->no_id = false;
	id->so_id = false;
	id->we_id = false;
	id->ea_id = false;
	id->f_id = false;
	id->c_id = false;
}

/**
 * @brief	Reads up to six nonempty lines and marks their identifiers
 *
 * @param[in,out]	line	Current allocated line, freed and replaced while reading
 * @param[in,out]	id	Identifier flags to update
 * @param[in]	fd	Scene descriptor to read; remains open
 * @return		0 after six recognized lines, 1 on invalid input or early EOF
 */
int	check_id(char **line, t_check_id *id, int fd)
{
	int	i;

	i = 0;
	while (*line && i < 6)
	{
		if ((*line)[0] == ' ')
		{
			*line = trim_line(*line);
			if (!*line)
				return (1);
		}
		if ((*line)[0] != '\n' && parse_line_texture(*line, id))
			return (1);
		if ((*line)[0] != '\n')
			i++;
		if (i == 6)
			return (0);
		free_and_null(line);
		*line = gnl(fd);
	}
	return (1);
}

/**
 * @brief	Frees an allocated line when it is not NULL
 *
 * @param[in]	line	Allocated line to release
 */
void	free_line(char *line)
{
	if (line)
		free(line);
}

/**
 * @brief	Checks that all required identifier flags are set
 *
 * @param[in]	id			Struct containing the identifier flags
 * @param[out]	exit_code	Exit code struct to fill if an identifier is missing
 * @return		0 if all identifiers were found, 1 otherwise
 */
int	check_flag_id(t_check_id *id, t_exit_code *exit_code)
{
	if (id->no_id == true)
	{
		if (id->so_id == true)
		{
			if (id->we_id == true)
			{
				if (id->ea_id == true)
				{
					if (id->f_id == true)
					{
						if (id->c_id == true)
						{
							return (0);
						}
					}
				}
			}
		}
	}
	exit_code_init(exit_code, E_WRO_O, WRO_O);
	return (1);
}
