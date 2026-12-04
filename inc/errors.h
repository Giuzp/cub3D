/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   errors.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:22:04 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/05 00:22:11 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#ifndef ERRORS_H
# define ERRORS_H

// enum for the errors
typedef enum e_error
{
	E_NO_ERR,
	E_MALLOC,
	E_ARGS,
	E_EXT,
	E_OPEN,
	E_EMPTY,
	E_PATH_M,
	E_PATH_W,
	E_COL_M,
	E_COL_W,
	E_WRO_O,
	E_SCENE_W,
	E_CHAR_UN,
	E_MULT_P,
	E_NO_P,
	E_EMPTY_L,
	E_OPEN_MAP,
	E_HOLE_MAP,
	E_MLX_INIT,
	E_WIN_FAIL,
	E_IMG_FAIL,
	E_ADDR_FAIL,
	E_NO_MAP,
	E_MAP_XXL,
	E_NUL
}	t_error;

typedef struct s_exit_code
{
	int		code;
	char	*message;
}	t_exit_code;

//define message for the errors
# define MALLOC		"Error!\nFailed malloc!"
# define ARGS		"Error!\nWrong number of argument!"
# define EXT		"Error!\nWrong file extension!"
# define OPEN		"Error!\nScene file doesn't exist or can't be open!"
# define EMPTY 		"Error!\nEmpty file!"
# define PATH_M		"Error!\nMissing path in scene file!"
# define PATH_W		"Error!\nPath file doesn't exist or can't be open!"
# define COL_M		"Error!\nMissing color in scene file!"
# define COL_W		"Error!\nWrong color in scene file!"
# define WRO_O 		"Error!\nWrong order or missing identifier!"
# define SCENE_W	"Error!\nUnidentified identifier in scene file!"
# define CHAR_UN	"Error!\nUnknown char in the map!"
# define MULT_P		"Error!\nMultiple players in map!"
# define NO_P		"Error!\nNo player in the map!"
# define EMPTY_L	"Error!\nEmpty line in map!"
# define OPEN_MAP	"Error!\nThe map is open!"
# define HOLE_MAP	"Error!\nThe map has a hole!"
# define NO_MAP		"Error!\nNo map in file!"
# define MAP_XXL	"Error!\nMap too big!"
# define NUL_BYTE	"Error!\nNUL byte in scene file!"

// mlx errors
# define MLX_INIT	"Error!\nMLX failed to initialize!"
# define WIN_FAIL	"Error!\nFailed to create MLX window!"
# define IMG_FAIL	"Error!\nFailed to create MLX image!"
# define ADDR_FAIL	"Error!\nFailed to access image pixel data!"

#endif
