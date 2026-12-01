/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   raycasting.h                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 11:45:32 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/01 14:12:19 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#ifndef RAYCASTING_H
# define RAYCASTING_H

# define FOV_DEG 66.0

// render
void	render_game(t_config *conf);

// backend
void	calculate_dist(t_config *conf, t_column *col, int i);

// frontend
void	render_column(t_config *conf, t_column *col, int i);

#endif
