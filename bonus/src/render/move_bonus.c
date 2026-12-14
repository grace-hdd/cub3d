/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/09 18:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/* walls and closed doors block (is_wall), and so do torches, barrels
   and pillars */
static int	blocks(t_game *game, int x, int y)
{
	return (is_wall(game, x, y) || sprite_blocks(game->map.grid[y][x]));
}

static int	hits_wall(t_game *game, double x, double y)
{
	return (blocks(game, (int)(x - MARGIN), (int)(y - MARGIN))
		|| blocks(game, (int)(x + MARGIN), (int)(y - MARGIN))
		|| blocks(game, (int)(x - MARGIN), (int)(y + MARGIN))
		|| blocks(game, (int)(x + MARGIN), (int)(y + MARGIN)));
}

static void	try_move(t_game *game, double dx, double dy)
{
	t_player	*p;

	p = &game->player;
	if (!hits_wall(game, p->x + dx, p->y))
		p->x += dx;
	if (!hits_wall(game, p->x, p->y + dy))
		p->y += dy;
}

void	rotate_player(t_player *p, double a)
{
	double	old_x;

	old_x = p->dir_x;
	p->dir_x = p->dir_x * cos(a) - p->dir_y * sin(a);
	p->dir_y = old_x * sin(a) + p->dir_y * cos(a);
	old_x = p->plane_x;
	p->plane_x = p->plane_x * cos(a) - p->plane_y * sin(a);
	p->plane_y = old_x * sin(a) + p->plane_y * cos(a);
}

void	move_player(t_game *game, double dt)
{
	t_player	*p;
	t_input		*in;
	double		m;

	p = &game->player;
	in = &game->input;
	m = MOVE_SPEED * dt;
	if (in->w)
		try_move(game, p->dir_x * m, p->dir_y * m);
	if (in->s)
		try_move(game, -p->dir_x * m, -p->dir_y * m);
	if (in->d)
		try_move(game, -p->dir_y * m, p->dir_x * m);
	if (in->a)
		try_move(game, p->dir_y * m, -p->dir_x * m);
	if (in->right)
		rotate_player(p, ROT_SPEED * dt);
	if (in->left)
		rotate_player(p, -ROT_SPEED * dt);
}
