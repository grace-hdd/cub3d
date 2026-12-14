/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_load_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	load_frame(t_game *game, int i)
{
	t_img	*tex;

	tex = &game->spr_tex[i];
	tex->ptr = mlx_xpm_file_to_image(game->mlx, sprite_path(i),
			&tex->width, &tex->height);
	if (!tex->ptr)
		return (print_error("cannot load a sprite texture"));
	tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,
			&tex->endian);
	if (!tex->addr)
		return (print_error("cannot read a sprite texture buffer"));
	return (0);
}

static int	count_sprites(t_game *game)
{
	int	x;
	int	y;
	int	count;

	count = 0;
	y = -1;
	while (++y < game->map.height)
	{
		x = -1;
		while (++x < game->map.width)
			if (is_sprite(game->map.grid[y][x]))
				count++;
	}
	return (count);
}

/* each sprite letter becomes a sprite in the middle of its cell */
static void	fill_sprites(t_game *game)
{
	int	x;
	int	y;
	int	i;

	i = 0;
	y = -1;
	while (++y < game->map.height)
	{
		x = -1;
		while (++x < game->map.width)
		{
			if (is_sprite(game->map.grid[y][x]))
			{
				game->sprites[i].x = x + 0.5;
				game->sprites[i].y = y + 0.5;
				set_sprite_kind(&game->sprites[i++], game->map.grid[y][x]);
				game->nb_gems += (game->map.grid[y][x] == 'G');
			}
		}
	}
}

int	load_sprites(t_game *game)
{
	int	i;

	i = 0;
	while (i < NB_SPR_TEX)
		if (load_frame(game, i++))
			return (1);
	game->nb_sprites = count_sprites(game);
	if (game->nb_sprites == 0)
		return (0);
	game->sprites = malloc(sizeof(t_sprite) * game->nb_sprites);
	if (!game->sprites)
		return (print_error("memory allocation failed"));
	fill_sprites(game);
	return (0);
}
