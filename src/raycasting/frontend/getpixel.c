#include "cub.h"

int get_pixel(t_image *img, int x, int y)
{
    char    *pixel;

    if (x < 0 || x >= img->width
        || y < 0 || y >= img->height)
        return (0);
    pixel = img->addr + (y * img->line_len)
        + (x * (img->bpp / 8));
    return (*(int *)pixel);
}

void draw_texture(t_image *frame, t_image *texture)
{
    int             x;
    int             y;
    unsigned int    color;

    y = 0;
    while (y < texture->height)
    {
        x = 0;
        while (x < texture->width)
        {
            color = get_pixel(texture, x, y);
            put_pixel(frame, x, y, color);
            x++;
        }
        y++;
    }
}

int rgb_to_color(int *rgb)
{
    int red;
    int green;
    int blue;
    int color;

    red = rgb[0] * 256 * 256;
    green = rgb[1] * 256;
    blue = rgb[2];
    color = red + green + blue;
    return (color);
}