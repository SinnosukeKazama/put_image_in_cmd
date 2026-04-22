#include "stb_image.h"
#include <string.h>
#define PUT_WIDTH_MAX 156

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
	int	r_ave;
	int	g_ave;
	int	b_ave;
	int	brightness;
}	t_image;






int	sum_3n(int a, int b, int c)
{
	return a+b+c;
}
void	put_brightness(int brightness)
{
	const char table[] = ".'`^,:;Il!i<>~+_-?][}{)(|\\/tfjrxnuvczXYUJCLQ0Zmwqpdkbhao*#MW&8%B@$";
	const int	levels = strlen(table) - 1;
	const int	i = brightness * levels / 255;
	if (i == levels)
		printf("\e[47m%c\e[49m", table[i]);
	else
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
void	average_rgb_in_range_of_roughness(t_image *img, t_data d, int crnt_i)
{
	img->r_ave = 0;
	img->g_ave = 0;
	img->b_ave = 0;
	for (size_t i = 0; i < img->roughness_h; ++i)
	{
		for (size_t j = 0; j < img->roughness_w; ++j)
		{
			int	index = crnt_i + (i * img->roughness_w + j) * d.channels;
			img->r_ave += d.data[index];	
			img->g_ave += d.data[index + 1];	
			img->b_ave += d.data[index + 2];	

		}
	}
	img->r_ave /= img->roughness_w * img->roughness_h;
	img->g_ave /= img->roughness_w * img->roughness_h;
	img->b_ave /= img->roughness_w * img->roughness_h;
}
void	put_data_as_mono(t_data d, t_image img)
{
	for (size_t i = 0; i < d.h; i += img.roughness_h)
	{
		for(size_t j = 0; j < d.w; j += img.roughness_w)
		{
			int	index = (i * d.w + j) * d.channels;
			average_rgb_in_range_of_roughness(&img, d, index);
			img.r = 299 * img.r_ave;
			img.g = 587 * img.g_ave;
			img.b = 114 * img.b_ave;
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
	img->r_ave = 0;
	img->g_ave = 0;
	img->b_ave = 0;
}

int main(void)
{
	const char	*filename = "f22_2048x1467.jpg";
	t_data d;
	t_image	i;
	if (!(d.data = stbi_load(filename, &d.w, &d.h, &d.channels, 0)))
	{
		printf("fail load:%s\n",filename);
		return 1;
	}

	printf("succseed load:%s\n",filename);
	printf("x=%i, y=%i, ch=%i\n",d.w, d.h, d.channels);
	
	init_image(&i);
	solve_roughness(&i, d);
	printf("roughness:w=%i, h=%i\n", i.roughness_w, i.roughness_h);
	printf("put_size:w=%i, h=%i\n", d.w / i.roughness_w, d.h / i.roughness_h);
	put_data_as_mono(d, i);
	stbi_image_free(d.data);
	return 0;
}
