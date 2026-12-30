/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   enemy_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 02:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 02:45:00 by sklaokli         ###   ########.fr       */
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

	game->enemies[idx].prev = game->enemies[idx].pos;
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

static void	sync_enemies(t_game *game, double t)
{
	int32_t	i;
	int32_t	f;
	int32_t	px;
	int32_t	py;

	i = 0;
	while (i < game->map.enemies)
	{
		px = game->gfx.offset.x + (int32_t)((game->enemies[i].prev.x
					+ (game->enemies[i].pos.x - game->enemies[i].prev.x) * t)
				* TILE_SIZE);
		py = game->gfx.offset.y + (int32_t)((game->enemies[i].prev.y
					+ (game->enemies[i].pos.y - game->enemies[i].prev.y) * t)
				* TILE_SIZE);
		f = 0;
		while (f < 4)
		{
			game->gfx.enemy[f]->instances[i].x = px;
			game->gfx.enemy[f]->instances[i].y = py;
			game->gfx.enemy[f]->instances[i].enabled
				= (f == (game->enemy_frame + i) % 4);
			f++;
		}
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
			game->state = STATE_LOSE;
			sl_putstr_fd("Moves: ", STDOUT_FILENO);
			sl_putnbr_fd(game->player.moves, STDOUT_FILENO);
			sl_putendl_fd("", STDOUT_FILENO);
			sl_putendl_fd("Game Over! Caught by an enemy.", STDOUT_FILENO);
			hud_update(game);
			return (true);
		}
		i++;
	}
	return (false);
}

void	enemy_update(t_game *game)
{
	int32_t	i;
	double	t;

	if (game->map.enemies <= 0 || game->state != STATE_PLAYING)
		return ;
	game->enemy_anim_timer += game->gfx.mlx->delta_time;
	if (game->enemy_anim_timer >= ENEMY_ANIM_TIME)
	{
		game->enemy_anim_timer -= ENEMY_ANIM_TIME;
		game->enemy_frame = (game->enemy_frame + 1) % 4;
	}
	game->enemy_step_timer += game->gfx.mlx->delta_time;
	if (game->enemy_step_timer >= ENEMY_STEP_TIME)
	{
		game->enemy_step_timer -= ENEMY_STEP_TIME;
		i = 0;
		while (i < game->map.enemies)
			step_enemy(game, i++);
	}
	t = game->enemy_step_timer / ENEMY_STEP_TIME;
	if (t > 1.0)
		t = 1.0;
	sync_enemies(game, t);
	enemy_check_hit(game);
}
