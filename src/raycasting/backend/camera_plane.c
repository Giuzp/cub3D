/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   camera_plane.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dcresce <dcresce@student.42lausanne.ch>    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 04/12/2026 22:37:38 by dcresce           #+#    #+#             */
/*   Updated: 05/12/2026 15:19:09 by dcresce          ###   ########.ch       */
/*                                                                            */
/* ************************************************************************** */

#include "cub.h"

/**
 * @brief	Scales the reference horizontal FOV to the current aspect ratio
 *
 * @param[in]	width	Positive viewport width in pixels
 * @param[in]	height	Positive viewport height in pixels
 * @return		Camera plane length preserving the reference vertical FOV
 *
 * FOV_DEG is the horizontal FOV at FOV_REFERENCE_ASPECT.
 */
double	get_plane_length(int width, int height)
{
	double	reference_plane;
	double	aspect;

	reference_plane = tan(FOV_DEG * 3.14159265358979323846 / 360.0);
	aspect = (double)width / height;
	return (reference_plane * aspect / FOV_REFERENCE_ASPECT);
}
