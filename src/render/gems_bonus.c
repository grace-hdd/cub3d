/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   gems_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/* writes n in decimal at buf, returns the number of digits */
static int	put_num(char *buf, int n)
{
	int	len;

	len = 0;
	if (n >= 10)
		len = put_num(buf, n / 10);
	buf[len] = '0' + n % 10;
	return (len + 1);
}

/* a gem is picked up when the player's center enters its cell: the cell
   becomes floor and the sprite is removed (the last one takes its place) */
void	collect_gems(t_game *game)
{
	int	x;
	int	y;
	int	i;

	x = (int)game->player.x;
	y = (int)game->player.y;
	if (game->map.grid[y][x] != 'G')
		return ;
	game->map.grid[y][x] = '0';
	game->gems++;
	i = 0;
	while (i < game->nb_sprites)
	{
		if ((int)game->sprites[i].x == x && (int)game->sprites[i].y == y)
		{
			game->nb_sprites--;
			game->sprites[i] = game->sprites[game->nb_sprites];
			return ;
		}
		i++;
	}
}

/* dark band under the minimap for the counter (drawn into the image) */
void	draw_hud(t_game *game)
{
	int	x;
	int	y;

	if (game->nb_gems == 0)
		return ;
	y = HUD_Y;
	while (y < HUD_Y + HUD_H)
	{
		x = MM_POS - MM_BORDER;
		while (x < MM_POS + MM_SIZE + MM_BORDER)
			put_pixel(&game->img, x++, y, MM_EDGE);
		y++;
	}
}

/* the text goes on the window, after the image: "Gems: 3 / 8" */
void	put_hud(t_game *game)
{
	char	buf[32];
	int		i;

	if (game->nb_gems == 0)
		return ;
	if (game->gems == game->nb_gems)
	{
		mlx_string_put(game->mlx, game->win, MM_POS + 8, HUD_Y + 15,
			HUD_DONE, "All gems found!");
		return ;
	}
	ft_strlcpy(buf, "Gems: ", 7);
	i = 6 + put_num(buf + 6, game->gems);
	ft_strlcpy(buf + i, " / ", 4);
	i += 3;
	i += put_num(buf + i, game->nb_gems);
	buf[i] = '\0';
	mlx_string_put(game->mlx, game->win, MM_POS + 8, HUD_Y + 15,
		HUD_TEXT, buf);
}
