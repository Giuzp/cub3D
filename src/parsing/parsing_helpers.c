/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 15:35:44 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/05 15:35:44 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Marks the configuration identifier matching the given letter
 *
 * @param[in]		letter	First character of the identifier
 * @param[in,out]	id		Struct containing the identifier flags
 */
void	check_letter(char letter, t_check_id *id)
{
	if (letter == 'N')
		id->no_id = true;
	else if (letter == 'S')
		id->so_id = true;
	else if (letter == 'W')
		id->we_id = true;
	else if (letter == 'E')
		id->ea_id = true;
	else if (letter == 'F')
		id->f_id = true;
	else if (letter == 'C')
		id->c_id = true;
}

/**
 * @brief	Checks whether all six identifier flags are set
 *
 * @param[in]	id	Identifier flags to inspect
 * @return		1 if all flags are set, 0 otherwise
 */
int	check_all_id(t_check_id *id)
{
	if (id->no_id == false)
		return (0);
	if (id->so_id == false)
		return (0);
	if (id->ea_id == false)
		return (0);
	if (id->we_id == false)
		return (0);
	if (id->f_id == false)
		return (0);
	if (id->c_id == false)
		return (0);
	return (1);
}

/**
 * @brief	Checks whether a string contains exactly two commas
 *
 * @param[in]	str	Color data to inspect; may be NULL
 * @return		true for exactly two commas, false otherwise
 */
bool	check_color_commas(char *str)
{
	int	i;
	int	commas;

	if (!str)
		return (false);
	i = 0;
	commas = 0;
	while (str[i])
	{
		if (str[i] == ',')
			commas++;
		i++;
	}
	return (commas == 2);
}
