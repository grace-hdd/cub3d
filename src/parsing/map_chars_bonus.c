/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_chars_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/* the bonus map also accepts D (a closed door) and the sprites:
   T (torch), G (gem), B (barrel), P (pillar) */
int	is_map_char(char c)
{
	return (c != '\0' && ft_strchr("01NSEW DTGBP", c) != NULL);
}

static char	cell_at(t_game *game, int x, int y)
{
	if (x < 0 || y < 0 || x >= game->map.width || y >= game->map.height)
		return (' ');
	return (game->map.grid[y][x]);
}

/* a door needs a wall on two opposite sides and no void around it */
static int	door_ok(t_game *game, int x, int y)
{
	char	l;
	char	r;
	char	u;
	char	d;

	l = cell_at(game, x - 1, y);
	r = cell_at(game, x + 1, y);
	u = cell_at(game, x, y - 1);
	d = cell_at(game, x, y + 1);
	if (l == ' ' || r == ' ' || u == ' ' || d == ' ')
		return (0);
	return ((l == '1' && r == '1') || (u == '1' && d == '1'));
}

int	check_doors(t_game *game)
{
	int	x;
	int	y;

	y = 0;
	while (y < game->map.height)
	{
		x = 0;
		while (x < game->map.width)
		{
			if (game->map.grid[y][x] == 'D' && !door_ok(game, x, y))
				return (print_error("a door must be between two walls"));
			x++;
		}
		y++;
	}
	return (0);
}
