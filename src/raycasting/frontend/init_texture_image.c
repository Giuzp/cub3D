#include "cub.h"

int	load_texture_image(void *mlx, t_image *texture, char *path);

/**
 * @brief	Loads the four directional wall textures
 *
 * @param[in,out]	conf	Texture paths, MiniLibX connection and destination images
 * @return		0 on success; exits after cleanup on a loading failure
 */
int	init_texture_image(t_config *conf)
{
	char	*path[4];
	int		i;

	i = 0;
	path[E_NO] = conf->path_no;
	path[E_SO] = conf->path_so;
	path[E_EA] = conf->path_ea;
	path[E_WE] = conf->path_we;
	while (i < 4)
	{
		if (load_texture_image(conf->mlx.mlx, &conf->mlx.textures[i], path[i]))
		{
			clean_exit(E_ADDR_FAIL, ADDR_FAIL, conf, NULL);
			return (1);
		}
		i++;
	}
	return (0);
}

/**
 * @brief	Loads an XPM image and retrieves its pixel buffer
 *
 * @param[in]	mlx	Initialized MiniLibX connection
 * @param[out]	texture	Destination image and metadata
 * @param[in]	path	Path to the XPM file
 * @return		0 on success, 1 if image loading or pixel access fails
 *
 * The caller owns the loaded image and must destroy it with MiniLibX.
 */
int	load_texture_image(void *mlx, t_image *texture, char *path)
{
	texture->img = mlx_xpm_file_to_image(mlx, path,
			&texture->width, &texture->height);
	if (!texture->img)
		return (1);
	texture->addr = mlx_get_data_addr(texture->img, &texture->bpp,
			&texture->line_len, &texture->endian);
	if (!texture->addr)
	{
		mlx_destroy_image(mlx, texture->img);
		texture->img = NULL;
		return (1);
	}
	return (0);
}
