/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 00:24:58 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/05 00:24:58 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

# define FOV_DEG 66.0
# define FOV_REFERENCE_ASPECT 1.7777777777777778

// render
void	render_game(t_config *conf);

// backend
double	get_plane_length(int width, int height);
void	init_camera_plane(t_config *conf);
void	calculate_dist(t_config *conf, t_column *col, int i);
void	run_dda(t_config *conf, t_ray *ray);

// frontend
int		init_texture_image(t_config *conf);
void	draw_texture(t_image *frame, t_image *texture);
int		get_pixel(t_image *img, int x, int y);
void	draw_background(t_config *conf);
int		rgb_to_color(int *rgb);
void	draw_column(t_config *conf, int x, t_column column);

#endif
