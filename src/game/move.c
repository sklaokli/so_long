/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   move.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static t_point	step_point(t_point pos, t_dir dir)
{
	if (dir == DIR_UP)
		pos.y--;
	else if (dir == DIR_DOWN)
		pos.y++;
	else if (dir == DIR_LEFT)
		pos.x--;
	else if (dir == DIR_RIGHT)
		pos.x++;
	return (pos);
}

static bool	can_enter(t_map *map, t_point dst)
{
	if (dst.x < 0 || dst.y < 0 || dst.x >= map->width || dst.y >= map->height)
		return (false);
	return (map->grid[dst.y][dst.x] != TILE_WALL);
}

static void	collect_coin(t_game *game, t_point dst)
{
	int32_t	idx;

	idx = game->map.coin_idx[dst.y * game->map.width + dst.x];
	game->map.grid[dst.y][dst.x] = TILE_EMPTY;
	game->gfx.coin->instances[idx].enabled = false;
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
		game->won = true;
		if (game->bonus_mode)
		{
			sl_putstr_fd("Moves: ", STDOUT_FILENO);
			sl_putnbr_fd(game->player.moves, STDOUT_FILENO);
			sl_putendl_fd("", STDOUT_FILENO);
		}
		sl_putendl_fd("You've won!", STDOUT_FILENO);
		mlx_close_window(game->gfx.mlx);
	}
}

bool	game_try_move(t_game *game, t_dir dir)
{
	t_point	dst;

	game->player.dir = dir;
	dst = step_point(game->player.pos, dir);
	if (!can_enter(&game->map, dst))
	{
		gfx_sync_player(game);
		return (false);
	}
	game->player.pos = dst;
	game->player.moves++;
	if (game->bonus_mode)
		game->player.anim_timer = ANIM_DURATION;
	else
		sl_putnbr_fd(game->player.moves, STDOUT_FILENO);
	if (game->bonus_mode)
		game->player.is_moving = true;
	else
		sl_putendl_fd("", STDOUT_FILENO);
	if (game->map.grid[dst.y][dst.x] == TILE_COIN)
		collect_coin(game, dst);
	gfx_sync_player(game);
	check_win(game);
	return (true);
}
