/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   walls.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/11 23:44:58 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/06 21:54:21 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	slice_bounds(t_slice *s, t_ray *ray)
{
	double	dist;

	dist = ray->perp_dist;
	if (dist < 0.0001)
		dist = 0.0001;
	s->line_h = WIN_H / dist;
	s->top = WIN_H / 2.0 - s->line_h / 2.0;
	s->start = 0;
	if (s->top > 0)
		s->start = (int)s->top;
	s->end = WIN_H;
	if (s->top + s->line_h < WIN_H)
		s->end = (int)(s->top + s->line_h);
}

static void	slice_tex_x(t_game *game, t_ray *ray, t_slice *s)
{
	double	wall_x;

	if (ray->side == 0)
		wall_x = game->player.y + ray->perp_dist * ray->dir_y;
	else
		wall_x = game->player.x + ray->perp_dist * ray->dir_x;
	wall_x -= floor(wall_x);
	s->tex_x = (int)(wall_x * s->tex->width);
	if ((ray->side == 0 && ray->dir_x < 0)
		|| (ray->side == 1 && ray->dir_y > 0))
		s->tex_x = s->tex->width - s->tex_x - 1;
	if (s->tex_x < 0)
		s->tex_x = 0;
	if (s->tex_x >= s->tex->width)
		s->tex_x = s->tex->width - 1;
}

static void	draw_wall_line(t_game *game, int x, t_ray *ray)
{
	t_slice	s;
	int		y;
	int		tex_y;

	s.tex = wall_texture(game, ray);
	slice_bounds(&s, ray);
	slice_tex_x(game, ray, &s);
	s.step = s.tex->height / s.line_h;
	s.tex_pos = (s.start - s.top) * s.step;
	if (s.tex_pos < 0)
		s.tex_pos = 0;
	y = s.start;
	while (y < s.end)
	{
		tex_y = (int)s.tex_pos;
		if (tex_y >= s.tex->height)
			tex_y = s.tex->height - 1;
		put_pixel(&game->img, x, y, texture_pixel(s.tex, s.tex_x, tex_y));
		s.tex_pos += s.step;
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
		game->zbuf[x] = ray.perp_dist;
		x++;
	}
}
