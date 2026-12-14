/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_cells.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/* walls, spaces and anything outside the grid stop the ray */
int	is_wall(t_game *game, int x, int y)
{
	char	c;

	if (x < 0 || y < 0 || x >= game->map.width || y >= game->map.height)
		return (1);
	c = game->map.grid[y][x];
	return (c == '1' || c == ' ');
}

t_img	*wall_texture(t_game *game, t_ray *ray)
{
	return (&game->textures[wall_texture_index(ray)]);
}

/* no door or torch textures in the mandatory part */
int	load_bonus_textures(t_game *game)
{
	(void)game;
	return (0);
}
