/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/09 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "cub3d.h"

/* minimap: a square in the top-left corner that scrolls with the player */
# define MM_POS 16
# define MM_SIZE 200
# define MM_TILE 12
# define MM_BORDER 3
# define MM_DOT 4
# define MM_RAY 14
# define MM_EDGE 0x000000
# define MM_WALL 0x8A8A8A
# define MM_FLOOR 0x2E2E2E
# define MM_VOID 0x121212
# define MM_PLAYER 0xE03C31

void	draw_minimap(t_game *game);

#endif
