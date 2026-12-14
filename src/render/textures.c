/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   textures.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/04 22:53:20 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/04 22:53:21 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d.h"

/*
** loads the 4 .xpm files (paths checked by the parser) into mlx images,
** then the door and torch textures (bonus only);
** called before init_window, so a broken .xpm fails before any window opens
*/
int	load_textures(t_game *game)
{
	int		i;
	t_img	*tex;

	if (init_mlx(game))
		return (1);
	i = 0;
	while (i < NB_TEX)
	{
		tex = &game->textures[i];
		tex->ptr = mlx_xpm_file_to_image(game->mlx, game->cfg.tex[i],
				&tex->width, &tex->height);
		if (!tex->ptr)
			return (print_error("cannot load a texture (invalid .xpm file)"));
		tex->addr = mlx_get_data_addr(tex->ptr, &tex->bpp, &tex->line_len,
				&tex->endian);
		if (!tex->addr)
			return (print_error("cannot read a texture buffer"));
		i++;
	}
	return (load_bonus_textures(game));
}
