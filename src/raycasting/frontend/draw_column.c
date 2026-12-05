#include "cub.h"

void	init_projection(t_projection *proj, t_mlx *mlx,
			t_image *texture, t_column column);
int		get_tex_y(t_projection *proj, t_image *texture, int y);

/**
 * @brief	Draws one clipped, textured wall column into the frame
 *
 * @param[in,out]	conf	Frame, wall textures and projection settings
 * @param[in]	x	Screen column in pixels
 * @param[in]	column	Wall distance, texture ID and horizontal texture coordinate
 */
void	draw_column(t_config *conf, int x, t_column column)
{
	t_image			*frame;
	t_image			*texture;
	t_projection	proj;
	int				tex_y;
	int				y;

	if (column.distance < 0.000001)
		column.distance = 0.000001;
	frame = &conf->mlx.frame;
	texture = &conf->mlx.textures[column.texture_id];
	init_projection(&proj, &conf->mlx, texture, column);
	y = proj.draw_start;
	while (y < proj.draw_end)
	{
		tex_y = get_tex_y(&proj, texture, y);
		put_pixel(frame, x, y, get_pixel(texture, proj.tex_x, tex_y));
		y++;
	}
}

/**
 * @brief	Calculates wall projection bounds and the texture column
 *
 * @param[out]	proj	Projection data to initialize
 * @param[in]	mlx	Frame dimensions and focal length
 * @param[in]	texture	Texture dimensions
 * @param[in]	column	Wall hit with a positive distance
 */
void	init_projection(t_projection *proj, t_mlx *mlx,
		t_image *texture, t_column column)
{
	double	wall_end;
	t_image	*frame;

	frame = &mlx->frame;
	proj->line_height = mlx->focal_length / column.distance;
	proj->wall_start = (frame->height - proj->line_height) / 2;
	wall_end = proj->wall_start + proj->line_height;
	if (proj->wall_start < 0)
		proj->draw_start = 0;
	else
		proj->draw_start = (int)proj->wall_start;
	if (wall_end > frame->height)
		proj->draw_end = frame->height;
	else
		proj->draw_end = ((int)wall_end);
	proj->tex_x = ((int)(column.wall_x * texture->width));
}

/**
 * @brief	Maps a screen row to a clamped vertical texture coordinate
 *
 * @param[in]	proj	Wall projection with a positive line height
 * @param[in]	texture	Texture with a positive height
 * @param[in]	y	Screen row in pixels
 * @return		Texture row between 0 and texture height minus one
 */
int	get_tex_y(t_projection *proj, t_image *texture, int y)
{
	double	pixel_position;
	double	ratio;
	int		tex_y;

	pixel_position = y - proj->wall_start;
	ratio = pixel_position / proj->line_height;
	tex_y = ratio * texture->height;
	if (tex_y < 0)
		tex_y = 0;
	if (tex_y >= texture->height)
		tex_y = texture->height - 1;
	return (tex_y);
}
