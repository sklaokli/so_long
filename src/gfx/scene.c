/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 02:45:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	place_cell(t_game *game, t_point p)
{
	char	tile;
	int32_t	idx;

	tile = game->map.grid[p.y][p.x];
	gfx_place(game, game->gfx.floor, p, Z_FLOOR);
	if (tile == TILE_WALL)
		gfx_place(game, game->gfx.wall, p, Z_WALL);
	else if (tile == TILE_COIN)
	{
		idx = gfx_place(game, game->gfx.coin, p, Z_COIN);
		game->map.coin_idx[p.y * game->map.width + p.x] = idx;
	}
}

static void	place_actors(t_game *game)
{
	int32_t	d;
	int32_t	idx;

	gfx_place(game, game->gfx.exit_closed, game->map.exit_pos, Z_EXIT);
	idx = gfx_place(game, game->gfx.exit_open, game->map.exit_pos, Z_EXIT);
	game->gfx.exit_open->instances[idx].enabled = false;
	d = 0;
	while (d < 4)
	{
		idx = gfx_place(game, game->gfx.idle[d], game->player.pos, Z_PLAYER);
		game->gfx.idle[d]->instances[idx].enabled
			= (d == (int32_t)game->player.dir);
		idx = gfx_place(game, game->gfx.walk0[d], game->player.pos, Z_PLAYER);
		game->gfx.walk0[d]->instances[idx].enabled = false;
		idx = gfx_place(game, game->gfx.walk1[d], game->player.pos, Z_PLAYER);
		game->gfx.walk1[d]->instances[idx].enabled = false;
		d++;
	}
}

void	gfx_build_scene(t_game *game)
{
	t_point	p;

	p.y = 0;
	while (p.y < game->map.height)
	{
		p.x = 0;
		while (p.x < game->map.width)
		{
			place_cell(game, p);
			p.x++;
		}
		p.y++;
	}
	place_actors(game);
}

void	gfx_sync_player_px(t_game *game, t_point px, int32_t frame)
{
	int32_t	d;
	int32_t	sx;
	int32_t	sy;
	bool	match;

	sx = game->gfx.offset.x + px.x;
	sy = game->gfx.offset.y + px.y;
	d = 0;
	while (d < 4)
	{
		match = (d == (int32_t)game->player.dir);
		game->gfx.idle[d]->instances[0].x = sx;
		game->gfx.idle[d]->instances[0].y = sy;
		game->gfx.idle[d]->instances[0].enabled = (match && frame == 0);
		game->gfx.walk0[d]->instances[0].x = sx;
		game->gfx.walk0[d]->instances[0].y = sy;
		game->gfx.walk0[d]->instances[0].enabled = (match && frame == 1);
		game->gfx.walk1[d]->instances[0].x = sx;
		game->gfx.walk1[d]->instances[0].y = sy;
		game->gfx.walk1[d]->instances[0].enabled = (match && frame == 2);
		d++;
	}
}

void	gfx_sync_player(t_game *game)
{
	t_point	px;

	px.x = game->player.pos.x * TILE_SIZE;
	px.y = game->player.pos.y * TILE_SIZE;
	gfx_sync_player_px(game, px, 0);
}
