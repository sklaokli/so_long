/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loop.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 02:45:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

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

static void	update_player_glide(t_game *game)
{
	t_point	px;
	t_dir	dir;
	double	t;

	if (game->player.glide_t < 1.0)
	{
		game->player.glide_t += game->gfx.mlx->delta_time / MOVE_COOLDOWN;
		if (game->player.glide_t < 1.0)
		{
			t = game->player.glide_t;
			px.x = (int32_t)((game->player.prev.x + (game->player.pos.x
							- game->player.prev.x) * t) * TILE_SIZE);
			px.y = (int32_t)((game->player.prev.y + (game->player.pos.y
							- game->player.prev.y) * t) * TILE_SIZE);
			gfx_sync_player_px(game, px, 1 + game->player.step_parity);
			return ;
		}
		game->player.glide_t = 1.0;
		game->player.prev = game->player.pos;
	}
	if (held_dir(game->gfx.mlx, &dir) && bonus_try_move(game, dir))
		if (game->state == STATE_PLAYING && !enemy_check_hit(game))
			hud_update(game);
	if (game->player.glide_t >= 1.0 && game->state == STATE_PLAYING)
		gfx_sync_player(game);
}

void	bonus_loop_hook(void *param)
{
	t_game	*game;

	game = param;
	if (game->state != STATE_PLAYING)
		return ;
	update_player_glide(game);
	coin_anim_update(game);
	enemy_update(game);
}
