/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   door_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/* 1 if the player's square (MARGIN around the center) overlaps cell x,y */
static int	player_in_cell(t_player *p, int x, int y)
{
	return (p->x + MARGIN > x && p->x - MARGIN < x + 1
		&& p->y + MARGIN > y && p->y - MARGIN < y + 1);
}

/* walks DOOR_REACH cells along the view and toggles the first door on the
   way; an open door the player stands in is not closed */
static void	toggle_door(t_game *game)
{
	t_player	*p;
	double		k;
	int			x;
	int			y;
	char		*c;

	p = &game->player;
	k = 0.1;
	while (k <= DOOR_REACH)
	{
		x = (int)(p->x + p->dir_x * k);
		y = (int)(p->y + p->dir_y * k);
		if (x < 0 || y < 0 || x >= game->map.width || y >= game->map.height)
			return ;
		c = &game->map.grid[y][x];
		if (*c == 'D')
			*c = 'O';
		else if (*c == 'O' && !player_in_cell(p, x, y))
			*c = 'D';
		if (*c == 'D' || *c == 'O' || *c == '1' || *c == ' ')
			return ;
		k += 0.1;
	}
}

/* called every frame: toggles once per press of E, even if X11 repeats
   the key while it is held */
void	use_door(t_game *game)
{
	if (game->input.door && !game->input.door_held)
		toggle_door(game);
	game->input.door_held = game->input.door;
}

int	door_key_press(int keycode, t_game *game)
{
	if (keycode == KEY_E)
		game->input.door = 1;
	return (key_press(keycode, game));
}

int	door_key_release(int keycode, t_game *game)
{
	if (keycode == KEY_E)
		game->input.door = 0;
	return (key_release(keycode, game));
}
