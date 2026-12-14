/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minimap_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/09 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

static int	cell_color(t_game *game, double wx, double wy)
{
	char	c;

	if (wx < 0 || wy < 0 || wx >= game->map.width || wy >= game->map.height)
		return (MM_VOID);
	c = game->map.grid[(int)wy][(int)wx];
	if (c == '1')
		return (MM_WALL);
	if (c == 'D')
		return (MM_DOOR);
	if (c == 'O')
		return (MM_OPEN);
	if (c == 'T')
		return (MM_TORCH);
	if (c == 'G')
		return (MM_GEM);
	if (c == 'B' || c == 'P')
		return (MM_PROP);
	if (c == ' ')
		return (MM_VOID);
	return (MM_FLOOR);
}

static void	fill_square(t_img *img, int pos, int size, int color)
{
	int	x;
	int	y;

	y = 0;
	while (y < size)
	{
		x = 0;
		while (x < size)
		{
			put_pixel(img, pos + x, pos + y, color);
			x++;
		}
		y++;
	}
}

static void	draw_cells(t_game *game)
{
	int		px;
	int		py;
	double	wx;
	double	wy;

	py = 0;
	while (py < MM_SIZE)
	{
		wy = game->player.y + (py - MM_SIZE / 2) / (double)MM_TILE;
		px = 0;
		while (px < MM_SIZE)
		{
			wx = game->player.x + (px - MM_SIZE / 2) / (double)MM_TILE;
			put_pixel(&game->img, MM_POS + px, MM_POS + py,
				cell_color(game, wx, wy));
			px++;
		}
		py++;
	}
}

static void	draw_dot(t_img *img, int c)
{
	int	x;
	int	y;

	y = -MM_DOT;
	while (y <= MM_DOT)
	{
		x = -MM_DOT;
		while (x <= MM_DOT)
		{
			if (x * x + y * y <= MM_DOT * MM_DOT)
				put_pixel(img, c + x, c + y, MM_PLAYER);
			x++;
		}
		y++;
	}
}

void	draw_minimap(t_game *game)
{
	int		c;
	double	k;

	fill_square(&game->img, MM_POS - MM_BORDER, MM_SIZE + 2 * MM_BORDER,
		MM_EDGE);
	draw_cells(game);
	c = MM_POS + MM_SIZE / 2;
	draw_dot(&game->img, c);
	k = 0;
	while (k < MM_RAY)
	{
		put_pixel(&game->img, c + (int)(game->player.dir_x * k),
			c + (int)(game->player.dir_y * k), MM_PLAYER);
		k += 0.5;
	}
}
