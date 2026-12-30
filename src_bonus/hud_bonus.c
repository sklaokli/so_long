/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	buf_cat(char *dst, size_t *pos, const char *src)
{
	size_t	i;

	i = 0;
	while (src[i])
	{
		dst[*pos] = src[i];
		(*pos)++;
		i++;
	}
	dst[*pos] = '\0';
}

static void	format_playing(t_game *game, char *buf, size_t *pos)
{
	char	num[16];

	if (!game->custom_map && game->level_idx >= 0)
	{
		buf_cat(buf, pos, "Lv.");
		sl_itoa_buf(game->level_idx + 1, num);
		buf_cat(buf, pos, num);
		buf_cat(buf, pos, "   ");
	}
	buf_cat(buf, pos, "Moves: ");
	sl_itoa_buf(game->player.moves, num);
	buf_cat(buf, pos, num);
	buf_cat(buf, pos, "   Coins: ");
	sl_itoa_buf(game->player.collected, num);
	buf_cat(buf, pos, num);
	buf_cat(buf, pos, "/");
	sl_itoa_buf(game->map.coins, num);
	buf_cat(buf, pos, num);
	buf_cat(buf, pos, "   [R] Reset   [M] Menu");
}

static void	format_end(t_game *game, char *buf, size_t *pos)
{
	char	num[16];

	if (game->state == STATE_WIN)
		buf_cat(buf, pos, "LEVEL CLEAR!  Moves: ");
	else
		buf_cat(buf, pos, "GAME OVER!  Moves: ");
	sl_itoa_buf(game->player.moves, num);
	buf_cat(buf, pos, num);
	if (game->state == STATE_WIN && !game->custom_map
		&& game->level_idx + 1 < LEVEL_COUNT)
		buf_cat(buf, pos, "   [ENTER] Next   [R] Replay   [M] Menu");
	else
		buf_cat(buf, pos, "   [R] Retry   [M] Menu   [ESC] Quit");
}

void	hud_update(t_game *game)
{
	char	text[128];
	size_t	pos;

	if (game->gfx.hud)
	{
		mlx_delete_image(game->gfx.mlx, game->gfx.hud);
		game->gfx.hud = NULL;
	}
	pos = 0;
	text[0] = '\0';
	if (game->state == STATE_MENU)
		buf_cat(text, &pos, "STARBOUND KNIGHT   |   Campaign Mode (9 Levels)");
	else if (game->state == STATE_PLAYING)
		format_playing(game, text, &pos);
	else
		format_end(game, text, &pos);
	game->gfx.hud = mlx_put_string(game->gfx.mlx, text, 12, 6);
	if (!game->gfx.hud)
		game_die(game, ERR_IMAGE);
	mlx_set_instance_depth(&game->gfx.hud->instances[0], Z_HUD);
}
