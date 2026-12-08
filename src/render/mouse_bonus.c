/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   mouse_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 18:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/09 18:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	mouse_capture(t_game *game)
{
	int	y;

	if (game->input.mouse)
		return (0);
	mlx_mouse_hide(game->mlx, game->win);
	mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);
	mlx_mouse_get_pos(game->mlx, game->win, &game->input.mouse_x, &y);
	game->input.mouse = 1;
	return (0);
}

int	mouse_click(int button, int x, int y, t_game *game)
{
	(void)button;
	(void)x;
	(void)y;
	return (mouse_capture(game));
}

int	mouse_release(t_game *game)
{
	focus_lost(game);
	mlx_mouse_show(game->mlx, game->win);
	return (0);
}

void	mouse_look(t_game *game)
{
	int	x;
	int	y;
	int	dx;

	if (!game->input.mouse)
		return ;
	mlx_mouse_get_pos(game->mlx, game->win, &x, &y);
	dx = x - game->input.mouse_x;
	game->input.mouse_x = x;
	if (dx != 0 && dx < MOUSE_JUMP && dx > -MOUSE_JUMP)
		rotate_player(&game->player, dx * MOUSE_SENS);
	if (x != WIN_W / 2 || y != WIN_H / 2)
	{
		mlx_mouse_move(game->mlx, game->win, WIN_W / 2, WIN_H / 2);
		mlx_mouse_get_pos(game->mlx, game->win, &game->input.mouse_x, &y);
	}
}
