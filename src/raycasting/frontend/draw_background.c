#include "cub.h"

void draw_background(t_config *conf)
{
    int             x;
    int             y;
    int             floor;
    int             ceiling;
    t_image         *frame;

    
    frame = &conf->mlx.frame;
    floor = rgb_to_color(conf->col_f);
    ceiling = rgb_to_color(conf->col_c);
    y = 0;
    while (y < frame->height)
    {
        x = 0;
        while (x < frame->width)
        {
            if (y < frame->height / 2)
                put_pixel(frame, x, y, ceiling);
            else
                put_pixel(frame, x, y, floor);
            x++;
        }
        y++;
    }
}