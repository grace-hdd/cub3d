/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/* far sprites first, so the near ones are drawn over them */
static void	sort_sprites(t_game *game)
{
	t_sprite	*s;
	t_sprite	tmp;
	int			i;
	int			j;

	s = game->sprites;
	i = -1;
	while (++i < game->nb_sprites)
		s[i].dist = (s[i].x - game->player.x) * (s[i].x - game->player.x)
			+ (s[i].y - game->player.y) * (s[i].y - game->player.y);
	i = 1;
	while (i < game->nb_sprites)
	{
		tmp = s[i];
		j = i - 1;
		while (j >= 0 && s[j].dist < tmp.dist)
		{
			s[j + 1] = s[j];
			j--;
		}
		s[j + 1] = tmp;
		i++;
	}
}

/* camera space: tx = to the side, ty = depth (like perp_dist for walls) */
static int	project(t_game *game, t_sprite *s, t_spr_draw *d)
{
	t_player	*p;
	double		inv;
	double		sx;
	double		sy;

	p = &game->player;
	sx = s->x - p->x;
	sy = s->y - p->y;
	inv = 1.0 / (p->plane_x * p->dir_y - p->dir_x * p->plane_y);
	d->tx = inv * (p->dir_y * sx - p->dir_x * sy);
	d->ty = inv * (-p->plane_y * sx + p->plane_x * sy);
	if (d->ty < SPR_NEAR)
		return (0);
	d->size = (int)(WIN_H / d->ty);
	d->left = (int)(WIN_W / 2.0 * (1.0 + d->tx / d->ty)) - d->size / 2;
	d->top = WIN_H / 2 - d->size / 2;
	return (1);
}

/* one screen column of the sprite; transparent pixels (None) are skipped */
static void	draw_stripe(t_game *game, t_spr_draw *d, int x)
{
	int				tex_x;
	int				y;
	int				end;
	unsigned int	color;

	tex_x = (x - d->left) * d->tex->width / d->size;
	y = d->top;
	if (y < 0)
		y = 0;
	end = d->top + d->size;
	if (end > WIN_H)
		end = WIN_H;
	while (y < end)
	{
		color = texture_pixel(d->tex, tex_x,
				(y - d->top) * d->tex->height / d->size);
		if (!(color & SPR_CLEAR))
			put_pixel(&game->img, x, y, color);
		y++;
	}
}

/* a column is drawn only where the sprite is nearer than the wall there */
static void	draw_sprite(t_game *game, t_sprite *s, int frame)
{
	t_spr_draw	d;
	int			x;
	int			end;

	if (!project(game, s, &d))
		return ;
	frame = (frame + (int)(s->x + s->y)) % s->nb_frames;
	d.tex = &game->spr_tex[s->tex + frame];
	x = d.left;
	if (x < 0)
		x = 0;
	end = d.left + d.size;
	if (end > WIN_W)
		end = WIN_W;
	while (x < end)
	{
		if (d.ty < game->zbuf[x])
			draw_stripe(game, &d, x);
		x++;
	}
}

void	draw_sprites(t_game *game)
{
	int	frame;
	int	i;

	sort_sprites(game);
	frame = (int)fmod(game->last_time * SPR_FPS, SPR_ANIM);
	i = 0;
	while (i < game->nb_sprites)
		draw_sprite(game, &game->sprites[i++], frame);
}
