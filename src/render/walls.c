/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 23:44:58 by grhaddad          #+#    #+#             */
/*   Updated: 2026/11/11 23:44:59 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* temporary (until 5.3): the middle pixel of the texture colors the slice */
static int	wall_color(t_game *game, t_ray *ray)
{
	t_img	*tex;

	tex = wall_texture(game, ray);
	return (texture_pixel(tex, tex->width / 2, tex->height / 2));
}

static void	draw_wall_line(t_game *game, int x, t_ray *ray)
{
	int	line_height;
	int	start;
	int	end;
	int	y;
	int	color;

	line_height = WIN_H;
	if (ray->perp_dist > 1.0)
		line_height = (int)(WIN_H / ray->perp_dist);
	start = WIN_H / 2 - line_height / 2;
	end = WIN_H / 2 + line_height / 2;
	if (start < 0)
		start = 0;
	if (end >= WIN_H)
		end = WIN_H - 1;
	color = wall_color(game, ray);
	y = start;
	while (y <= end)
	{
		put_pixel(&game->img, x, y, color);
		y++;
	}
}

void	draw_walls(t_game *game)
{
	t_ray	ray;
	int		x;

	x = 0;
	while (x < WIN_W)
	{
		cast_ray(game, x, &ray);
		draw_wall_line(game, x, &ray);
		x++;
	}
}
