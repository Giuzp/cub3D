/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_config.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:29:29 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/03 18:29:34 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GET_CONFIG_H
# define GET_CONFIG_H
# define MAX_WALKABLE_TILES 4096
# include "cub.h"

//get config from the .cub file
t_config	*get_config(char *map_path);

//file store
t_config	*read_store_cubfile(int fd, char *map_path);
int			crop_isspace(char *line, int i);
void		exit_code_init(t_exit_code *exit_code, int code_error,
				char *message);
int			check_if_path_exist(char *line, int i, t_exit_code *exit_code);
int			check_color(char *line, int i, t_exit_code *exit_code);
int			check_other_identifier(char *line);
int			check_identifier(char *line, int *i, t_exit_code *exit_code);
int			check_map_is_ok(int fd, t_exit_code *exit_code);
char		*trim_line(char *line);
t_config	*config_init(char **buffer, t_exit_code *exit_code);
void		check_letter(char letter, t_check_id *id);
int			check_extention(char *str);
int			parse_line_texture(char *str, t_check_id *id);
char		*ft_strndup(char *str, int n);
int			check_all_id(t_check_id *id);
bool		check_color_commas(char *str);

//Map store and validation
char		**store_map(int fd);			//store the map from the .cub file
void		validate_map(char **map, t_player *p);	//check map
int			count_lines(char **map);		//count lines in map
char		**dup_array(char **array);		//duplicates the map for flood fill
bool		check_for_missing_spots(char **map, int *x, int *y);
void		count_walkable_tiles(char **map, int i, int j);
char		**init_discovered(char **map);
#endif
