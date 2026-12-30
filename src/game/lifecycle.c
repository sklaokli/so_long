/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifecycle.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	game_init(t_game *game)
{
	sl_bzero(game, sizeof(t_game));
	game->state = STATE_MENU;
	game->level_idx = -1;
	game->player.dir = DIR_DOWN;
	game->player.glide_t = 1.0;
}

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

void	game_destroy(t_game *game)
{
	level_unload(game);
	if (game->gfx.mlx)
	{
		mlx_terminate(game->gfx.mlx);
		game->gfx.mlx = NULL;
		game->gfx.bg = NULL;
	}
}

void	game_die(t_game *game, const char *reason)
{
	game_destroy(game);
	sl_putendl_fd(ERR_PREFIX, STDERR_FILENO);
	if (reason)
		sl_putendl_fd(reason, STDERR_FILENO);
	exit(EXIT_FAILURE);
}
