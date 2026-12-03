/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 18:35:00 by dcresce           #+#    #+#             */
/*   Updated: 2026/12/03 18:35:00 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINIMAP_H
//defines
# define MINIMAP_H
# define MP_PERCENT 75
# define TS	64

//functions
void	render_minimap(t_config *conf);
char	**init_minimap(int width, int height);
void	reveal_tile(t_config *conf, int x, int y);

#endif
