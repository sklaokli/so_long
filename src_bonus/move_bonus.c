/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 04:10:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static bool	next_walkable(t_map *map, t_point pos, t_dir dir, t_point *dst)
{
	*dst = pos;
	dst->x += (dir == DIR_RIGHT) - (dir == DIR_LEFT);
	dst->y += (dir == DIR_DOWN) - (dir == DIR_UP);
	if (dst->x < 0 || dst->y < 0
		|| dst->x >= map->width || dst->y >= map->height)
		return (false);
	return (map->grid[dst->y][dst->x] != TILE_WALL);
}

static void	collect_coin(t_game *game, t_point dst)
{
	int32_t	idx;
	int32_t	f;

	idx = game->map.coin_idx[dst.y * game->map.width + dst.x];
	game->map.grid[dst.y][dst.x] = TILE_EMPTY;
	f = 0;
	while (f < 4)
	{
		game->gfx.coin_anim[f]->instances[idx].enabled = false;
		f++;
	}
	game->player.collected++;
	if (game->player.collected == game->map.coins)
	{
		game->exit_unlocked = true;
		game->gfx.exit_closed->instances[0].enabled = false;
		game->gfx.exit_open->instances[0].enabled = true;
	}
}

static void	check_win(t_game *game)
{
	if (!game->exit_unlocked)
		return ;
	if (game->player.pos.x == game->map.exit_pos.x
		&& game->player.pos.y == game->map.exit_pos.y)
	{
		game->state = STATE_WIN;
		if (game->level_idx >= 0 && game->level_idx < LEVEL_COUNT)
			game->cleared[game->level_idx] = true;
		sl_putstr_fd("Moves: ", STDOUT_FILENO);
		sl_putnbr_fd(game->player.moves, STDOUT_FILENO);
		sl_putendl_fd("", STDOUT_FILENO);
		sl_putendl_fd("You've won!", STDOUT_FILENO);
		gfx_sync_player(game);
		hud_update(game);
	}
}

bool	bonus_try_move(t_game *game, t_dir dir)
{
	t_point	dst;

	game->player.dir = dir;
	if (!next_walkable(&game->map, game->player.pos, dir, &dst))
	{
		gfx_sync_player(game);
		return (false);
	}
	game->player.prev = game->player.pos;
	game->player.pos = dst;
	game->player.moves++;
	game->player.glide_t = 0.0;
	game->player.step_parity = !game->player.step_parity;
	if (game->map.grid[dst.y][dst.x] == TILE_COIN)
		collect_coin(game, dst);
	check_win(game);
	return (true);
}
