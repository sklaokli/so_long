/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coin_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 02:40:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 02:45:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	set_coin_frame(t_game *game, int32_t idx, int32_t active)
{
	int32_t	f;

	f = 0;
	while (f < 4)
	{
		game->gfx.coin_anim[f]->instances[idx].enabled = (f == active);
		f++;
	}
}

static void	sync_coins(t_game *game)
{
	t_point	p;
	int32_t	idx;

	p.y = 0;
	while (p.y < game->map.height)
	{
		p.x = 0;
		while (p.x < game->map.width)
		{
			if (game->map.grid[p.y][p.x] == TILE_COIN)
			{
				idx = game->map.coin_idx[p.y * game->map.width + p.x];
				set_coin_frame(game, idx, (game->coin_frame + p.x + p.y) % 4);
			}
			p.x++;
		}
		p.y++;
	}
}

void	coin_anim_init(t_game *game)
{
	t_point	p;
	int32_t	f;

	game->gfx.coin_anim[0] = game->gfx.coin;
	game->gfx.coin_anim[1] = gfx_load_image(game, SPR_COIN_1);
	game->gfx.coin_anim[2] = gfx_load_image(game, SPR_COIN_2);
	game->gfx.coin_anim[3] = gfx_load_image(game, SPR_COIN_3);
	p.y = 0;
	while (p.y < game->map.height)
	{
		p.x = 0;
		while (p.x < game->map.width)
		{
			if (game->map.grid[p.y][p.x] == TILE_COIN)
			{
				f = 1;
				while (f < 4)
					gfx_place(game, game->gfx.coin_anim[f++], p, Z_COIN);
			}
			p.x++;
		}
		p.y++;
	}
	sync_coins(game);
}

void	coin_anim_update(t_game *game)
{
	game->coin_anim_timer += game->gfx.mlx->delta_time;
	if (game->coin_anim_timer < COIN_ANIM_TIME)
		return ;
	game->coin_anim_timer -= COIN_ANIM_TIME;
	game->coin_frame = (game->coin_frame + 1) % 4;
	sync_coins(game);
}

void	coin_anim_reset(t_game *game)
{
	game->coin_anim_timer = 0.0;
	game->coin_frame = 0;
	sync_coins(game);
}
