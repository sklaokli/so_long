/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   anim_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:38:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	gfx_load_bonus_sprites(t_game *game)
{
	game->gfx.move[DIR_UP] = gfx_load_image(game, SPR_MOVE_UP);
	game->gfx.move[DIR_DOWN] = gfx_load_image(game, SPR_MOVE_DOWN);
	game->gfx.move[DIR_LEFT] = gfx_load_image(game, SPR_MOVE_LEFT);
	game->gfx.move[DIR_RIGHT] = gfx_load_image(game, SPR_MOVE_RIGHT);
	game->gfx.enemy[0] = gfx_load_image(game, SPR_ENEMY_0);
	game->gfx.enemy[1] = gfx_load_image(game, SPR_ENEMY_1);
}

void	gfx_place_bonus_player(t_game *game)
{
	int32_t	d;
	int32_t	idx;

	d = 0;
	while (d < 4)
	{
		idx = gfx_place(game, game->gfx.move[d], game->player.pos, Z_PLAYER);
		game->gfx.move[d]->instances[idx].enabled = false;
		d++;
	}
}

static bool	held_dir(mlx_t *mlx, t_dir *dir)
{
	if (mlx_is_key_down(mlx, MLX_KEY_W) || mlx_is_key_down(mlx, MLX_KEY_UP))
		*dir = DIR_UP;
	else if (mlx_is_key_down(mlx, MLX_KEY_S)
		|| mlx_is_key_down(mlx, MLX_KEY_DOWN))
		*dir = DIR_DOWN;
	else if (mlx_is_key_down(mlx, MLX_KEY_A)
		|| mlx_is_key_down(mlx, MLX_KEY_LEFT))
		*dir = DIR_LEFT;
	else if (mlx_is_key_down(mlx, MLX_KEY_D)
		|| mlx_is_key_down(mlx, MLX_KEY_RIGHT))
		*dir = DIR_RIGHT;
	else
		return (false);
	return (true);
}

static void	update_hold_move(t_game *game)
{
	t_dir	dir;

	if (!held_dir(game->gfx.mlx, &dir))
	{
		game->player.move_timer = 0.0;
		return ;
	}
	game->player.move_timer -= game->gfx.mlx->delta_time;
	if (game->player.move_timer <= 0.0)
	{
		game->player.move_timer = MOVE_COOLDOWN;
		if (game_try_move(game, dir) && !game->won && !enemy_check_hit(game))
			hud_update(game);
	}
}

void	bonus_loop_hook(void *param)
{
	t_game	*game;

	game = param;
	if (game->won || game->lost)
		return ;
	if (game->player.is_moving)
	{
		game->player.anim_timer -= game->gfx.mlx->delta_time;
		if (game->player.anim_timer <= 0.0)
		{
			game->player.is_moving = false;
			game->player.anim_timer = 0.0;
			gfx_sync_player(game);
		}
	}
	update_hold_move(game);
	enemy_update(game);
}
