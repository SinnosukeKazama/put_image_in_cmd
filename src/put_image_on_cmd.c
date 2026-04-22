#include "../include/put_image_on_cmd.h"

int	sum_3n(int a, int b, int c)
{
	return a+b+c;
}
void	put_brightness(int brightness)
{
	const char table[] = " .'`^,:;Il!i<>~+_-?][}{)(|\\/tfjrxnuvczXYUJCLQ0Zmwqpdkbhao*#MW&8%B@$";
	const int	levels = strlen(table) - 1;
	const int	i = brightness * levels / 255;
//	if (i == levels)
//		printf("\e[47m%c\e[49m", table[i]);
//	else
		printf("%c", table[i]);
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
void	put_data_as_mono(t_image img, t_data d)
{
	for (size_t i = 0; i < d.h; i += img.roughness_h)
	{
		for(size_t j = 0; j < d.w; j += img.roughness_w)
		{
			int	index = (i * d.w + j) * d.channels;
			img.r = 299 * d.data[index];
			img.g = 587 * d.data[index + 1];
			img.b = 114 * d.data[index + 2];
			img.brightness = sum_3n(img.r, img.g, img.b) / 1000;
			put_brightness(img.brightness);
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
