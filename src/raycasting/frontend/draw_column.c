#include "cub.h"

void	init_projection(t_projection *proj, t_image *frame,
			t_image *texture, t_column column);
int		get_tex_y(t_projection *proj, t_image *texture, int y);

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
	init_projection(&proj, frame, texture, column);
	y = proj.draw_start;
	while (y < proj.draw_end)
	{
		tex_y = get_tex_y(&proj, texture, y);
		put_pixel(frame, x, y, get_pixel(texture, proj.tex_x, tex_y));
		y++;
	}
}

void	init_projection(t_projection *proj, t_image *frame,
		t_image *texture, t_column column)
{
	double	wall_end;
	double	focal_length;

	focal_length = frame->width
		/ (2.0 * get_plane_length(frame->width, frame->height));
	proj->line_height = focal_length / column.distance;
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
