#include "../include/put_image_on_cmd.h"

int	sum_3n(int a, int b, int c)
{
	return a+b+c;
}
int	imax(int a, int b)
{
	if (a > b)
		return a;
	return b;
}
int	imin(int a, int b)
{
	if (a < b)
		return b;
	return a;
}

void	put_pixel(t_image img)
{
//	const char table[] = " .'`^,:;Il!i<>~+_-?][}{)(|\\/tfjrxnuvczXYUJCQ0Zmwqpdkbhao*#MW&8%B@$";
//	const int	levels = strlen(table) - 1;
//	const int	i = img.brightness * levels / 255;

	printf("\033[48;2;%d;%d;%dm%c\033[0m", img.r, img.g, img.b, ' ');
	
}
void	solve_roughness(t_image *img, t_data d)
{
	if (img->roughness_w <= 0)
		img->roughness_w = 1;
	if (img->roughness_h <= 0)
		img->roughness_h = 1;
	while (d.w / img->roughness_w > PUT_WIDTH_MAX)
		img->roughness_w++;
	img->roughness_h = img->roughness_w * 2;
}
void	set_rgbw(t_image *img, const int r, const int g, const int b)
{
	img->r = r;
	img->g = g;
	img->b = b;
	img->brightness = sum_3n(299 * img->r, 587 * img->g, 114 * img->b) / 1000;

}
	
void	put_data_as_color(t_image img, t_data d)
{
	for (size_t i = 0; i < d.h; i += img.roughness_h)
	{
		for(size_t j = 0; j < d.w; j += img.roughness_w)
		{
			int	index = (i * d.w + j) * d.channels;
			set_rgbw(&img, d.data[index], d.data[index + 1], d.data[index + 2]);
			put_pixel(img);
		}
		puts("");
	}
}
void	init_image(t_image *img)
{
	img->roughness_w = 1;
	img->roughness_h = 1;
	img->r = 0;
	img->g = 0;
	img->b = 0;
}
