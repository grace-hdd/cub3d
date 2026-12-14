/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprite_kind_bonus.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: grhaddad <grhaddad@student.42beirut.com>   +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/13 12:00:00 by grhaddad          #+#    #+#             */
/*   Updated: 2026/12/13 12:00:00 by grhaddad         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "cub3d_bonus.h"

/* texture slots: torch 0-3, gem 4-7, barrel 8, pillar 9 */
char	*sprite_path(int i)
{
	if (i == 0)
		return ("textures/minecraft/torch_0.xpm");
	if (i == 1)
		return ("textures/minecraft/torch_1.xpm");
	if (i == 2)
		return ("textures/minecraft/torch_2.xpm");
	if (i == 3)
		return ("textures/minecraft/torch_3.xpm");
	if (i == 4)
		return ("textures/minecraft/gem_0.xpm");
	if (i == 5)
		return ("textures/minecraft/gem_1.xpm");
	if (i == 6)
		return ("textures/minecraft/gem_2.xpm");
	if (i == 7)
		return ("textures/minecraft/gem_3.xpm");
	if (i == 8)
		return ("textures/minecraft/barrel.xpm");
	return ("textures/minecraft/pillar.xpm");
}

int	is_sprite(char c)
{
	return (c == 'T' || c == 'G' || c == 'B' || c == 'P');
}

/* the player cannot walk into a torch, a barrel or a pillar; a gem is
   picked up instead */
int	sprite_blocks(char c)
{
	return (c == 'T' || c == 'B' || c == 'P');
}

/* first texture slot and number of animation frames of each kind */
void	set_sprite_kind(t_sprite *s, char c)
{
	s->tex = SPR_TORCH;
	s->nb_frames = 4;
	if (c == 'G')
		s->tex = SPR_GEM;
	else if (c == 'B' || c == 'P')
	{
		s->tex = SPR_BARREL;
		if (c == 'P')
			s->tex = SPR_PILLAR;
		s->nb_frames = 1;
	}
}
