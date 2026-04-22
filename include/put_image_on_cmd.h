#ifndef PUT_IMAGE_ON_CMD_H
#define PUT_IMAGE_ON_CMD_H
#include "stb_image.h"
#include <string.h>
#define PUT_WIDTH_MAX 200//156

typedef struct	s_data
{
	unsigned char *data;
	int		w;
	int		h;
	int		channels;
}		t_data;

typedef struct	s_image
{
	int	roughness_w;
	int	roughness_h;
	int	r;
	int	g;
	int	b;
	int	brightness;
}	t_image;

void	init_image(t_image *img);
int	sum_3n(int a, int b, int c);
void	put_brightness(int brightness);
void	solve_roughness(t_image *img, t_data d);
void	put_data_as_color(t_image img, t_data d);
#endif//PUT_IMAGE_ON_CMD_H
