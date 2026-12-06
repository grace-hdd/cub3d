/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/05 19:10:30 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/06 20:40:37 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

static void	try_move(t_game *game, double dx, double dy)
{
	t_player	*p;
	double		mx;
	double		my;

	p = &game->player;
	mx = MARGIN;
	if (dx < 0)
		mx = -MARGIN;
	my = MARGIN;
	if (dy < 0)
		my = -MARGIN;
	if (dx != 0 && !is_wall(game, (int)(p->x + dx + mx), (int)p->y))
		p->x += dx;
	if (dy != 0 && !is_wall(game, (int)(p->x), (int)(p->y + dy + my)))
		p->y += dy;
}

void	move_player(t_game *game)
{
	t_player	*p;
	t_input		*in;

	p = &game->player;
	in = &game->input;
	if (in->w)
		try_move(game, p->dir_x * MOVE_SPEED, p->dir_y * MOVE_SPEED);
	if (in->s)
		try_move(game, -p->dir_x * MOVE_SPEED, -p->dir_y * MOVE_SPEED);
	if (in->d)
		try_move(game, -p->dir_y * MOVE_SPEED, p->dir_x * MOVE_SPEED);
	if (in->a)
		try_move(game, p->dir_y * MOVE_SPEED, -p->dir_x * MOVE_SPEED);
}
