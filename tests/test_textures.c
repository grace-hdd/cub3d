#include "cub3d.h"

static int	g_fails;

static void	check(char *name, int ok)
{
	printf("%-44s %s\n", name, ok ? "ok" : "FAIL");
	g_fails += !ok;
}

static unsigned int	get(t_img *img, int x, int y)
{
	return (*(unsigned int *)(img->addr + y * img->line_len
		+ x * (img->bpp / 8)));
}

/* paths of the 4 textures; the parser would have stored malloc'd strings */
static int	run(char *p0, char *p1, char *p2, char *p3)
{
	t_game	g;
	int		ret;
	char	*paths[4];
	int		i;

	paths[0] = p0;
	paths[1] = p1;
	paths[2] = p2;
	paths[3] = p3;
	init_game(&g);
	i = 0;
	while (i < NB_TEX)
	{
		g.cfg.tex[i] = ft_strdup(paths[i]);
		i++;
	}
	if (init_window(&g))
		return (-1);
	ret = load_textures(&g);
	if (ret == 0)
	{
		check("size 4x4", g.textures[NO].width == 4
			&& g.textures[EA].height == 4);
		check("left pixel red, right pixel blue", get(&g.textures[SO], 0, 0)
			== 0xFF0000 && get(&g.textures[SO], 3, 0) == 0x0000FF);
	}
	free_game(&g);
	return (ret);
}

int	main(void)
{
	char	*good;

	good = "tests/textures/two_colors.xpm";
	check("4 valid files load", run(good, good, good, good) == 0);
	check("garbage .xpm in slot 3 fails",
		run(good, good, "tests/textures/bad.xpm", good) == 1);
	check("missing file in slot 1 fails",
		run("tests/textures/none.xpm", good, good, good) == 1);
	printf("texture test: %s\n", g_fails ? "FAILED" : "ok");
	return (g_fails != 0);
}
