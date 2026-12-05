/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   wall_texture.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 22:53:05 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/04 22:53:06 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** The texture is named after the direction the player looks to see it:
** a ray going north hits the wall that is "to the north" -> NO.
** side 0: vertical face (ray moving in x), side 1: horizontal face (y).
*/
int	wall_texture_index(t_ray *ray)
{
	if (ray->side == 0)
	{
		if (ray->dir_x > 0)
			return (EA);
		return (WE);
	}
	if (ray->dir_y > 0)
		return (SO);
	return (NO);
}

t_img	*wall_texture(t_game *game, t_ray *ray)
{
	return (&game->textures[wall_texture_index(ray)]);
}

int	texture_pixel(t_img *tex, int x, int y)
{
	return (*(unsigned int *)(tex->addr + y * tex->line_len
		+ x * (tex->bpp / 8)));
}
