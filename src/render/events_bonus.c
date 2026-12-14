/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   events_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/09 18:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

int	close_game(t_game *game)
{
	mlx_loop_end(game->mlx);
	return (0);
}

static double	get_time(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec + tv.tv_usec / 1000000.0);
}

static int	render_frame(t_game *game)
{
	double	now;
	double	dt;

	now = get_time();
	dt = now - game->last_time;
	game->last_time = now;
	if (dt > 0.1)
		dt = 0.1;
	mouse_look(game);
	use_door(game);
	move_player(game, dt);
	collect_gems(game);
	draw_background(game);
	draw_walls(game);
	draw_sprites(game);
	draw_minimap(game);
	draw_hud(game);
	mlx_put_image_to_window(game->mlx, game->win, game->img.ptr, 0, 0);
	put_hud(game);
	return (0);
}

void	run_game(t_game *game)
{
	mlx_hook(game->win, 2, 1L << 0, door_key_press, game);
	mlx_hook(game->win, 3, 1L << 1, door_key_release, game);
	mlx_hook(game->win, 4, 1L << 2, mouse_click, game);
	mlx_hook(game->win, 9, 1L << 21, mouse_capture, game);
	mlx_hook(game->win, 10, 1L << 21, mouse_release, game);
	mlx_hook(game->win, 17, 0, close_game, game);
	mlx_loop_hook(game->mlx, render_frame, game);
	game->last_time = get_time();
	render_frame(game);
	mlx_loop(game->mlx);
}
