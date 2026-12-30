/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sprites_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 04:10:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	gfx_load_bonus_sprites(t_game *game)
{
	game->gfx.walk0[DIR_UP] = gfx_load_image(game, SPR_WALK0_UP);
	game->gfx.walk0[DIR_DOWN] = gfx_load_image(game, SPR_WALK0_DOWN);
	game->gfx.walk0[DIR_LEFT] = gfx_load_image(game, SPR_WALK0_LEFT);
	game->gfx.walk0[DIR_RIGHT] = gfx_load_image(game, SPR_WALK0_RIGHT);
	game->gfx.walk1[DIR_UP] = gfx_load_image(game, SPR_WALK1_UP);
	game->gfx.walk1[DIR_DOWN] = gfx_load_image(game, SPR_WALK1_DOWN);
	game->gfx.walk1[DIR_LEFT] = gfx_load_image(game, SPR_WALK1_LEFT);
	game->gfx.walk1[DIR_RIGHT] = gfx_load_image(game, SPR_WALK1_RIGHT);
	game->gfx.enemy[0] = gfx_load_image(game, SPR_ENEMY_0);
	game->gfx.enemy[1] = gfx_load_image(game, SPR_ENEMY_1);
	game->gfx.enemy[2] = gfx_load_image(game, SPR_ENEMY_2);
	game->gfx.enemy[3] = gfx_load_image(game, SPR_ENEMY_3);
}

void	gfx_place_bonus_player(t_game *game)
{
	int32_t	d;
	int32_t	idx;

	d = 0;
	while (d < 4)
	{
		idx = gfx_place(game, game->gfx.walk0[d], game->player.pos, Z_PLAYER);
		game->gfx.walk0[d]->instances[idx].enabled = false;
		idx = gfx_place(game, game->gfx.walk1[d], game->player.pos, Z_PLAYER);
		game->gfx.walk1[d]->instances[idx].enabled = false;
		d++;
	}
}
