/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   structs.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 21:21:14 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/04 21:21:29 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#ifndef STRUCTS_H
# define STRUCTS_H

# include <stdbool.h>

typedef struct s_vec2
{
	double	x;
	double	y;
}	t_vec2;

typedef struct s_player
{
	t_vec2	pos;
	t_vec2	dir;
	t_vec2	plane;
}	t_player;

typedef struct s_ray
{
	t_vec2	dir;
	int		map_x;
	int		map_y;
	int		step_x;
	int		step_y;
	double	side_dist_x;
	double	side_dist_y;
	double	delta_dist_x;
	double	delta_dist_y;
	int		side;
}	t_ray;

typedef struct s_keys
{
	bool	forward;
	bool	backward;
	bool	strafe_left;
	bool	strafe_right;
	bool	turn_left;
	bool	turn_right;
}	t_keys;

typedef enum e_id
{
	E_NO,
	E_SO,
	E_EA,
	E_WE
}	t_id;

typedef struct s_column
{
	double	distance;
	double	wall_x;
	t_id	texture_id;
}	t_column;

typedef struct s_check_id
{
	bool	no_id;
	bool	so_id;
	bool	we_id;
	bool	ea_id;
	bool	f_id;
	bool	c_id;
}			t_check_id;

typedef struct s_image
{
	int		height;
	int		width;
	void	*img;
	char	*addr;
	int		bpp;
	int		line_len;
	int		endian;
}	t_image;

typedef struct s_projection
{
    double     line_height;
    double     wall_start;
    int     draw_start;
    int     draw_end;
    int     tex_x;
}   t_projection;

typedef struct s_mlx
{
	int		height;
	int		width;
	void	*mlx;
	void	*win;
	t_image	frame;
	t_image textures[4];
}	t_mlx;

typedef struct s_minimap
{
	int		width;
	int		height;
	int		offset_x;
	int		offset_y;
	bool	enabled;
	char	**minimap;
	char	**discovered;	//Discovered tiles map
}	t_minimap;

typedef struct s_textures
{
	int	no;
	int	so;
	int	we;
	int	ea;
}	t_textures;

typedef struct s_config
{
	// Map layout, row count and individually cached row widths
	char		**map;
	int			map_h;
	int			*map_w;
	// path to the texture files
	char		*path_no;
	char		*path_so;
	char		*path_we;
	char		*path_ea;
	//floor and ceiling colors in 8-bit RGB
	int			col_f[3];
	int			col_c[3];
	// Player infos
	t_player	p;
	t_keys		keys;
	double		last_time;
	// mlx image data
	t_mlx		mlx;
	// minimap
	t_minimap	mp;
}	t_config;

#endif
