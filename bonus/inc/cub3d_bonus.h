/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cub3d_bonus.h                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/09 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/09 01:35:06 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CUB3D_BONUS_H
# define CUB3D_BONUS_H

# include "cub3d.h"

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
# define MM_DOOR 0x8B5A2B
# define MM_OPEN 0x4A3520
# define MM_TORCH 0xFFA020
# define MM_GEM 0x40E0F0
# define MM_PROP 0xA070D0

# define HUD_Y 228
# define HUD_H 22
# define HUD_TEXT 0x40E0F0
# define HUD_DONE 0xFFD040

# define MOUSE_SENS 0.0025
# define MOUSE_JUMP 400

# define KEY_E 101
# define DOOR_REACH 1.5
# define DOOR_TEX "textures/minecraft/door.xpm"

# define SPR_TORCH 0
# define SPR_GEM 4
# define SPR_BARREL 8
# define SPR_PILLAR 9
# define SPR_FPS 8
# define SPR_ANIM 4
# define SPR_NEAR 0.1
# define SPR_CLEAR 0xFF000000

typedef struct s_spr_draw
{
	t_img	*tex;
	double	tx;
	double	ty;
	int		size;
	int		left;
	int		top;
}			t_spr_draw;

void	draw_minimap(t_game *game);
void	rotate_player(t_player *p, double a);
int		mouse_capture(t_game *game);
int		mouse_click(int button, int x, int y, t_game *game);
int		mouse_release(t_game *game);
void	mouse_look(t_game *game);
void	use_door(t_game *game);
int		door_key_press(int keycode, t_game *game);
int		door_key_release(int keycode, t_game *game);
int		load_sprites(t_game *game);
void	draw_sprites(t_game *game);
char	*sprite_path(int i);
int		is_sprite(char c);
int		sprite_blocks(char c);
void	set_sprite_kind(t_sprite *s, char c);
void	collect_gems(t_game *game);
void	draw_hud(t_game *game);
void	put_hud(t_game *game);

#endif
