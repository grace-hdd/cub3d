/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map_cells_bonus.c                                  :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/* walls, closed doors, spaces and anything outside the grid stop the ray;
   an open door (O) does not */
int	is_wall(t_game *game, int x, int y)
{
	char	c;

	if (x < 0 || y < 0 || x >= game->map.width || y >= game->map.height)
		return (1);
	c = game->map.grid[y][x];
	return (c == '1' || c == ' ' || c == 'D');
}

t_img	*wall_texture(t_game *game, t_ray *ray)
{
	if (game->map.grid[ray->map_y][ray->map_x] == 'D')
		return (&game->door);
	return (&game->textures[wall_texture_index(ray)]);
}

/* the door texture, then the torch frames and the torch list */
int	load_bonus_textures(t_game *game)
{
	t_img	*tex;

	tex = &game->door;
	tex->ptr = mlx_xpm_file_to_image(game->mlx, DOOR_TEX,
			&tex->width, &tex->height);
	if (!tex->ptr)
		return (print_error("cannot load the door texture " DOOR_TEX));
	tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,
			&tex->endian);
	if (!tex->addr)
		return (print_error("cannot read the door texture buffer"));
	return (load_sprites(game));
}
