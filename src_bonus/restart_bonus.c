/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   restart_bonus.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	level_unload(t_game *game)
{
	gfx_clear_scene(game);
	sl_free_grid(game->map.grid);
	free(game->map.coin_idx);
	free(game->enemies);
	game->enemies = NULL;
	sl_bzero(&game->map, sizeof(t_map));
	sl_bzero(&game->player, sizeof(t_player));
	game->player.dir = DIR_DOWN;
	game->player.glide_t = 1.0;
	game->coin_anim_timer = 0.0;
	game->enemy_step_timer = 0.0;
	game->enemy_anim_timer = 0.0;
	game->coin_frame = 0;
	game->enemy_frame = 0;
	game->exit_unlocked = false;
}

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
			game->map.grid[i / game->map.width][i % game->map.width]
				= TILE_COIN;
		i++;
	}
	coin_anim_reset(game);
}

void	bonus_restart(t_game *game)
{
	restore_coins(game);
	game->state = STATE_PLAYING;
	game->exit_unlocked = false;
	game->gfx.exit_closed->instances[0].enabled = true;
	game->gfx.exit_open->instances[0].enabled = false;
	game->player.pos = game->map.start;
	game->player.prev = game->map.start;
	game->player.dir = DIR_DOWN;
	game->player.moves = 0;
	game->player.collected = 0;
	game->player.step_parity = 0;
	game->player.glide_t = 1.0;
	gfx_sync_player(game);
	enemy_reset(game);
	hud_update(game);
}
