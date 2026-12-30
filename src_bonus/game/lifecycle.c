/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   lifecycle.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	game_init(t_game *game, bool bonus_mode)
{
	sl_bzero(game, sizeof(t_game));
	game->state = STATE_PLAYING;
	game->bonus_mode = bonus_mode;
	game->level_idx = -1;
	game->player.dir = DIR_DOWN;
	game->player.glide_t = 1.0;
}

void	game_destroy(t_game *game)
{
	sl_free_grid(game->map.grid);
	game->map.grid = NULL;
	free(game->map.coin_idx);
	game->map.coin_idx = NULL;
	free(game->enemies);
	game->enemies = NULL;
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
