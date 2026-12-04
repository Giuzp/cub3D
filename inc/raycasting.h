/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/29 21:45:46 by dcresce           #+#    #+#             */
/*   Updated: 2026/11/29 21:45:46 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

// render
void	render_game(t_config *conf);

// backend
void	calculate_dist(t_config *conf, t_column *col, int i);

// frontend
void	render_column(t_config *conf, t_column *col, int i);
int     init_texture_image(t_config *conf);
void    draw_texture(t_image *frame, t_image *texture);
int     get_pixel(t_image *img, int x, int y);
void    draw_background(t_config *conf);
int     rgb_to_color(int *rgb);
void draw_column(t_config *conf, int x, t_column column);

#endif
