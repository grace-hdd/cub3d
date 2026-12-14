/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 23:45:32 by grhaddad          #+#    #+#             */
/*   Updated: 2026/11/11 23:45:34 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* connects to the display once; load_textures and init_window both call it */
int	init_mlx(t_game *game)
{
	if (game->mlx)
		return (0);
	game->mlx = mlx_init();
	if (!game->mlx)
		return (print_error("cannot connect to the display"));
	return (0);
}

int	init_window(t_game *game)
{
	if (init_mlx(game))
		return (1);
	game->win = mlx_new_window(game->mlx, WIN_W, WIN_H, "cub3D");
	if (!game->win)
		return (print_error("cannot create the window"));
	game->img.ptr = mlx_new_image(game->mlx, WIN_W, WIN_H);
	if (!game->img.ptr)
		return (print_error("cannot create the image"));
	game->img.addr = mlx_get_data_addr(game->img.ptr, &game->img.bpp,
			&game->img.line_len, &game->img.endian);
	if (!game->img.addr)
		return (print_error("cannot read the image buffer"));
	return (0);
}

void	put_pixel(t_img *img, int x, int y, int color)
{
	char	*dst;

	if (x < 0 || y < 0 || x >= WIN_W || y >= WIN_H)
		return ;
	dst = img->addr + y * img->line_len + x * (img->bpp / 8);
	*(unsigned int *)dst = color;
}

static void	destroy_textures(t_game *game)
{
	int	i;

	i = 0;
	while (i < NB_TEX)
	{
		if (game->textures[i].ptr)
			mlx_destroy_image(game->mlx, game->textures[i].ptr);
		game->textures[i].ptr = NULL;
		i++;
	}
	if (game->door.ptr)
		mlx_destroy_image(game->mlx, game->door.ptr);
	game->door.ptr = NULL;
	i = 0;
	while (i < NB_SPR_TEX)
	{
		if (game->spr_tex[i].ptr)
			mlx_destroy_image(game->mlx, game->spr_tex[i].ptr);
		game->spr_tex[i++].ptr = NULL;
	}
}

void	destroy_window(t_game *game)
{
	destroy_textures(game);
	if (game->img.ptr)
		mlx_destroy_image(game->mlx, game->img.ptr);
	if (game->win)
		mlx_destroy_window(game->mlx, game->win);
	if (game->mlx)
	{
		mlx_destroy_display(game->mlx);
		free(game->mlx);
	}
	game->img.ptr = NULL;
	game->win = NULL;
	game->mlx = NULL;
}
