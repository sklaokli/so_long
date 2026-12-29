/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   hud_bonus.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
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

static void	format_hud(t_game *game, char *buf)
{
	char	num[16];
	size_t	pos;

	pos = 0;
	buf[0] = '\0';
	buf_cat(buf, &pos, "Moves: ");
	sl_itoa_buf(game->player.moves, num);
	buf_cat(buf, &pos, num);
	buf_cat(buf, &pos, "  Coins: ");
	sl_itoa_buf(game->player.collected, num);
	buf_cat(buf, &pos, num);
	buf_cat(buf, &pos, "/");
	sl_itoa_buf(game->map.coins, num);
	buf_cat(buf, &pos, num);
	buf_cat(buf, &pos, "  [R] Reset");
}

void	hud_update(t_game *game)
{
	char	text[80];

	if (game->gfx.hud)
	{
		mlx_delete_image(game->gfx.mlx, game->gfx.hud);
		game->gfx.hud = NULL;
	}
	format_hud(game, text);
	game->gfx.hud = mlx_put_string(game->gfx.mlx, text, 8, 6);
	if (!game->gfx.hud)
		game_die(game, ERR_IMAGE);
	mlx_set_instance_depth(&game->gfx.hud->instances[0], Z_HUD);
}
