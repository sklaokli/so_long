/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 02:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 02:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static bool	enemy_can_enter(t_game *game, t_point dst, int32_t self)
{
	char	tile;
	int32_t	i;

	if (dst.x < 0 || dst.y < 0
		|| dst.x >= game->map.width || dst.y >= game->map.height)
		return (false);
	tile = game->map.grid[dst.y][dst.x];
	if (tile == TILE_WALL || tile == TILE_COIN || tile == TILE_EXIT)
		return (false);
	i = 0;
	while (i < game->map.enemies)
	{
		if (i != self && game->enemies[i].pos.x == dst.x
			&& game->enemies[i].pos.y == dst.y)
			return (false);
		i++;
	}
	return (true);
}

static void	step_enemy(t_game *game, int32_t idx)
{
	t_point	dst;
	t_dir	dir;
	int32_t	tries;

	dir = game->enemies[idx].dir;
	tries = 0;
	while (tries < 2)
	{
		dst = game->enemies[idx].pos;
		dst.x += (dir == DIR_RIGHT) - (dir == DIR_LEFT);
		dst.y += (dir == DIR_DOWN) - (dir == DIR_UP);
		if (enemy_can_enter(game, dst, idx))
		{
			game->enemies[idx].pos = dst;
			game->enemies[idx].dir = dir;
			return ;
		}
		dir = (t_dir)(dir ^ 1);
		tries++;
	}
}

static void	sync_enemies(t_game *game)
{
	int32_t	i;
	int32_t	px;
	int32_t	py;

	i = 0;
	while (i < game->map.enemies)
	{
		px = game->enemies[i].pos.x * TILE_SIZE;
		py = game->enemies[i].pos.y * TILE_SIZE;
		game->gfx.enemy[0]->instances[i].x = px;
		game->gfx.enemy[0]->instances[i].y = py;
		game->gfx.enemy[0]->instances[i].enabled = (game->enemy_frame == 0);
		game->gfx.enemy[1]->instances[i].x = px;
		game->gfx.enemy[1]->instances[i].y = py;
		game->gfx.enemy[1]->instances[i].enabled = (game->enemy_frame == 1);
		i++;
	}
}

bool	enemy_check_hit(t_game *game)
{
	int32_t	i;

	i = 0;
	while (i < game->map.enemies)
	{
		if (game->enemies[i].pos.x == game->player.pos.x
			&& game->enemies[i].pos.y == game->player.pos.y)
		{
			game->lost = true;
			sl_putstr_fd("Moves: ", STDOUT_FILENO);
			sl_putnbr_fd(game->player.moves, STDOUT_FILENO);
			sl_putendl_fd("", STDOUT_FILENO);
			sl_putendl_fd("Game Over! Caught by an enemy.", STDOUT_FILENO);
			mlx_close_window(game->gfx.mlx);
			return (true);
		}
		i++;
	}
	return (false);
}

void	enemy_update(t_game *game)
{
	int32_t	i;
	bool	dirty;

	if (game->map.enemies <= 0 || game->won || game->lost)
		return ;
	dirty = false;
	game->enemy_anim_timer += game->gfx.mlx->delta_time;
	if (game->enemy_anim_timer >= ENEMY_ANIM_TIME)
	{
		game->enemy_anim_timer = 0.0;
		game->enemy_frame = !game->enemy_frame;
		dirty = true;
	}
	game->enemy_step_timer += game->gfx.mlx->delta_time;
	if (game->enemy_step_timer >= ENEMY_STEP_TIME)
	{
		game->enemy_step_timer = 0.0;
		i = 0;
		while (i < game->map.enemies)
			step_enemy(game, i++);
		dirty = true;
	}
	if (dirty)
		sync_enemies(game);
	enemy_check_hit(game);
}
