#include "../include/put_image_on_cmd.h"
#include <dirent.h>
#include <string.h>

static void	put_info(t_image img, t_data d)
{

	printf("x=%i, y=%i, ch=%i\n",d.w, d.h, d.channels);
	printf("roughness:w=%i, h=%i\n", img.roughness_w, img.roughness_h);
	printf("put_size:w=%i, h=%i\n", d.w / img.roughness_w, d.h / img.roughness_h);
}
size_t	ft_strlcpy(char *dest, const char *src, size_t size)
{
	size_t	i;

	i = 0;
	if (size > 0)
	{
		while (src[i] != '\0' && i < size - 1)
		{
			dest[i] = src[i];
			++i;
		}
		dest[i] = '\0';
	}
	return (strlen(src));
}
char	*ft_strjoin(char const *s1, char const *s2)
{
	char			*jointed_s;
	const size_t	len_s1 = strlen(s1);
	const size_t	len_s2 = strlen(s2);
	const size_t	num_allocate = len_s1 + len_s2 + 1;

	if (!s1 || !s2)
		return (calloc(1, sizeof(char)));
	jointed_s = (char *)calloc(num_allocate, sizeof(char));
	if (jointed_s)
	{
		ft_strlcpy(jointed_s, s1, len_s1 + 1);
		ft_strlcpy(&jointed_s[len_s1], s2, len_s2 + 1);
		return (jointed_s);
	}
	return (NULL);
}
/*
int	verify_arg(int ac, char **av)
{
	if (ac < 2)
		return ;
}*/
int main(void)
{
	DIR	*dir;
	const char	*dirname_image = "./image/";
	char	*file_image;
	struct dirent *dp;
	t_data d;
	t_image	i;
	if (!(dir = opendir(dirname_image)))
	{
		printf("fail opendir\n");
		return 1;
	}
	printf("opened dir\n");
	while ((dp = readdir(dir)) != NULL) {
		if (!(file_image = ft_strjoin(dirname_image, dp->d_name)))
		{
			closedir(dir);
			return 1;
		}
		if ((strstr(file_image, ".png") == NULL) && (strstr(file_image, ".jpg") == NULL))
		{
			free(file_image);
			continue;
		}	
		printf("%s\n", file_image);
		if (!(d.data = stbi_load(file_image, &d.w, &d.h, &d.channels, 0)))
		{
			printf("fail load:%s\n",file_image);
			free(file_image);
			closedir(dir);
			return 1;
		}
		printf("succseed load:%s\n",file_image);	
		init_image(&i);
		solve_roughness(&i, d);
		put_info(i, d);
		put_data_as_color(i, d);
	
		stbi_image_free(d.data);
		free(file_image);
	}
	closedir(dir);
	return 0;
}
