#include "cub3d.h"

/* 7x7 room; the four textures are 1x1 files of different colors:
** the pixel in the middle of the screen must have the color of the face seen */
static char	g_rows[7][8] = {"1111111", "1000001", "1000001", "1000001",
	"1000001", "1000001", "1111111"};
static char	*g_grid[7];
static int	g_fails;

static void	check(char *name, int ok)
{
	printf("%-44s %s\n", name, ok ? "ok" : "FAIL");
	g_fails += !ok;
}

static void	test_index(void)
{
	t_ray	r;

	r = (t_ray){.side = 1, .dir_y = -0.7, .dir_x = 0.3};
	check("side 1, going north -> NO", wall_texture_index(&r) == NO);
	r = (t_ray){.side = 1, .dir_y = 0.7, .dir_x = -0.3};
	check("side 1, going south -> SO", wall_texture_index(&r) == SO);
	r = (t_ray){.side = 0, .dir_x = 0.8, .dir_y = -0.1};
	check("side 0, going east  -> EA", wall_texture_index(&r) == EA);
	r = (t_ray){.side = 0, .dir_x = -0.8, .dir_y = 0.1};
	check("side 0, going west  -> WE", wall_texture_index(&r) == WE);
}

static void	set_paths(t_game *g, char **paths)
{
	int	i;

	i = 0;
	while (i < NB_TEX)
	{
		g->cfg.tex[i] = ft_strdup(paths[i]);
		i++;
	}
}

static unsigned int	center(t_game *g, char spawn)
{
	unsigned int	c;

	g->player.x = 3;
	g->player.y = 3;
	g->player.spawn = spawn;
	init_player_view(g);
	draw_background(g);
	draw_walls(g);
	c = *(unsigned int *)(g->img.addr + (WIN_H / 2) * g->img.line_len
			+ (WIN_W / 2) * (g->img.bpp / 8));
	return (c);
}

int	main(void)
{
	t_game	g;
	char	*paths[4] = {"tests/textures/red.xpm", "tests/textures/green.xpm",
		"tests/textures/blue.xpm", "tests/textures/yellow.xpm"};
	int		i;

	test_index();
	ft_bzero(&g, sizeof(g));
	init_game(&g);
	for (i = 0; i < 7; i++)
		g_grid[i] = g_rows[i];
	g.map.grid = g_grid;
	g.map.width = 7;
	g.map.height = 7;
	set_paths(&g, paths);
	if (init_window(&g) || load_textures(&g))
		return (g.map.grid = NULL, free_game(&g), 1);
	check("facing N: sees NO (red)", center(&g, 'N') == 0xFF0000);
	check("facing S: sees SO (green)", center(&g, 'S') == 0x00FF00);
	check("facing W: sees WE (blue)", center(&g, 'W') == 0x0000FF);
	check("facing E: sees EA (yellow)", center(&g, 'E') == 0xFFFF00);
	g.map.grid = NULL;
	g.map.height = 0;
	free_game(&g);
	printf("wall texture test: %s\n", g_fails ? "FAILED" : "ok");
	return (g_fails != 0);
}
