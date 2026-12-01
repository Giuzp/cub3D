/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parsing_helpers.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:32:44 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/01 13:32:54 by dcresce          ###   ########.ch       */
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
 * @brief	Checks if all the paths and colors have been found
 * 
 * @param[in]	id	id struct
 * 
 * Used in check_map_is_ok, here only to respect norminette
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
 * @brief	Check for the correct syntax of the color line
 * 
 * @param[in]	str	String with the color line
 * @return	1 on success, 0 on failure
 *
 * Used in checking_parsing, here only to respect norminette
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
		{
			if (i == 0 || !ft_isdigit(str[i - 1])
				|| !ft_isdigit(str[i + 1]))
				return (false);
			commas++;
		}
		i++;
	}
	return (commas == 2);
}
