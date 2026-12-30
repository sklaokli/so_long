/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static bool	key_to_dir(keys_t key, t_dir *dir)
{
	if (key == MLX_KEY_W || key == MLX_KEY_UP)
		*dir = DIR_UP;
	else if (key == MLX_KEY_S || key == MLX_KEY_DOWN)
		*dir = DIR_DOWN;
	else if (key == MLX_KEY_A || key == MLX_KEY_LEFT)
		*dir = DIR_LEFT;
	else if (key == MLX_KEY_D || key == MLX_KEY_RIGHT)
		*dir = DIR_RIGHT;
	else
		return (false);
	return (true);
}

static void	handle_end_key(t_game *game, keys_t key)
{
	int32_t	next;

	if (key == MLX_KEY_ESCAPE)
		mlx_close_window(game->gfx.mlx);
	else if (key == MLX_KEY_R)
		bonus_restart(game);
	else if (key == MLX_KEY_M)
		menu_open(game);
	else if (game->state == STATE_WIN
		&& (key == MLX_KEY_ENTER || key == MLX_KEY_SPACE)
		&& !game->custom_map && game->level_idx + 1 < LEVEL_COUNT)
	{
		next = game->level_idx + 1;
		game->menu_cursor = next;
		level_start(game, level_path(next), next);
	}
}

static void	handle_play_key(t_game *game, keys_t key)
{
	t_dir	dir;

	if (key == MLX_KEY_ESCAPE)
		mlx_close_window(game->gfx.mlx);
	else if (key == MLX_KEY_R)
		bonus_restart(game);
	else if (key == MLX_KEY_M)
		menu_open(game);
	else if (game->player.glide_t >= 0.65 && key_to_dir(key, &dir))
	{
		if (bonus_try_move(game, dir) && game->state == STATE_PLAYING
			&& !enemy_check_hit(game))
			hud_update(game);
	}
}

void	bonus_key_hook(mlx_key_data_t key, void *param)
{
	t_game	*game;

	game = param;
	if (key.action != MLX_PRESS)
		return ;
	if (game->state == STATE_MENU)
		menu_key_hook(game, key.key);
	else if (game->state == STATE_PLAYING)
		handle_play_key(game, key.key);
	else
		handle_end_key(game, key.key);
}
