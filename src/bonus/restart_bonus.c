/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   restart_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	restore_coins(t_game *game)
{
	int32_t	total;
	int32_t	i;
	int32_t	idx;

	total = game->map.width * game->map.height;
	i = 0;
	while (i < total)
	{
		idx = game->map.coin_idx[i];
		if (idx >= 0)
		{
			game->map.grid[i / game->map.width][i % game->map.width]
				= TILE_COIN;
			game->gfx.coin->instances[idx].enabled = true;
		}
		i++;
	}
}

void	restart_level(t_game *game)
{
	restore_coins(game);
	game->exit_unlocked = false;
	game->gfx.exit_closed->instances[0].enabled = true;
	game->gfx.exit_open->instances[0].enabled = false;
	game->player.pos = game->map.start;
	game->player.dir = DIR_DOWN;
	game->player.moves = 0;
	game->player.collected = 0;
	game->player.anim_timer = 0.0;
	game->player.move_timer = 0.0;
	game->player.is_moving = false;
	gfx_sync_player(game);
	enemy_reset(game);
	hud_update(game);
}
