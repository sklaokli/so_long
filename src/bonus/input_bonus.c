/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   input_bonus.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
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

void	bonus_key_hook(mlx_key_data_t key, void *param)
{
	t_game	*game;
	t_dir	dir;

	game = param;
	if (key.action != MLX_PRESS)
		return ;
	if (key.key == MLX_KEY_ESCAPE)
	{
		mlx_close_window(game->gfx.mlx);
		return ;
	}
	if (key.key == MLX_KEY_R)
	{
		restart_level(game);
		return ;
	}
	if (key_to_dir(key.key, &dir))
	{
		game->player.move_timer = MOVE_COOLDOWN;
		if (game_try_move(game, dir) && !game->won && !enemy_check_hit(game))
			hud_update(game);
	}
}
