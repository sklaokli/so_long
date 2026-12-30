/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_init_bonus.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 02:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 02:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static bool	is_open_tile(t_game *game, int32_t x, int32_t y)
{
	char	tile;

	if (x < 0 || y < 0 || x >= game->map.width || y >= game->map.height)
		return (false);
	tile = game->map.grid[y][x];
	return (tile != TILE_WALL && tile != TILE_COIN && tile != TILE_EXIT);
}

static t_dir	pick_patrol_dir(t_game *game, t_point p)
{
	if (is_open_tile(game, p.x + 1, p.y))
		return (DIR_RIGHT);
	if (is_open_tile(game, p.x - 1, p.y))
		return (DIR_LEFT);
	if (is_open_tile(game, p.x, p.y + 1))
		return (DIR_DOWN);
	if (is_open_tile(game, p.x, p.y - 1))
		return (DIR_UP);
	return (DIR_RIGHT);
}

static void	spawn_enemy(t_game *game, int32_t idx, t_point p)
{
	int32_t	inst;

	game->enemies[idx].start = p;
	game->enemies[idx].pos = p;
	game->map.grid[p.y][p.x] = TILE_EMPTY;
	gfx_place(game, game->gfx.enemy[0], p, Z_ENEMY);
	inst = gfx_place(game, game->gfx.enemy[1], p, Z_ENEMY);
	game->gfx.enemy[1]->instances[inst].enabled = false;
}

void	enemy_init(t_game *game)
{
	t_point	p;
	int32_t	idx;

	if (game->map.enemies <= 0)
		return ;
	game->enemies = sl_calloc((size_t)game->map.enemies, sizeof(t_enemy));
	if (!game->enemies)
		game_die(game, ERR_ALLOC);
	idx = 0;
	p.y = 0;
	while (p.y < game->map.height)
	{
		p.x = 0;
		while (p.x < game->map.width)
		{
			if (game->map.grid[p.y][p.x] == TILE_ENEMY)
				spawn_enemy(game, idx++, p);
			p.x++;
		}
		p.y++;
	}
	while (--idx >= 0)
		game->enemies[idx].dir = pick_patrol_dir(game, game->enemies[idx].pos);
}

void	enemy_reset(t_game *game)
{
	int32_t	i;
	int32_t	px;
	int32_t	py;

	game->enemy_step_timer = 0.0;
	game->enemy_anim_timer = 0.0;
	game->enemy_frame = 0;
	game->lost = false;
	i = 0;
	while (i < game->map.enemies)
	{
		game->enemies[i].pos = game->enemies[i].start;
		game->enemies[i].dir = pick_patrol_dir(game, game->enemies[i].pos);
		px = game->enemies[i].pos.x * TILE_SIZE;
		py = game->enemies[i].pos.y * TILE_SIZE;
		game->gfx.enemy[0]->instances[i].x = px;
		game->gfx.enemy[0]->instances[i].y = py;
		game->gfx.enemy[0]->instances[i].enabled = true;
		game->gfx.enemy[1]->instances[i].x = px;
		game->gfx.enemy[1]->instances[i].y = py;
		game->gfx.enemy[1]->instances[i].enabled = false;
		i++;
	}
}
