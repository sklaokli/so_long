/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scene.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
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

static void	sync_sprite(mlx_image_t *img, t_point px, bool enabled)
{
	if (!img)
		return ;
	img->instances[0].x = px.x;
	img->instances[0].y = px.y;
	img->instances[0].enabled = enabled;
}

void	gfx_sync_player(t_game *game)
{
	int32_t	d;
	t_point	px;
	bool	match;

	px.x = game->player.pos.x * TILE_SIZE;
	px.y = game->player.pos.y * TILE_SIZE;
	d = 0;
	while (d < 4)
	{
		match = (d == (int32_t)game->player.dir);
		sync_sprite(game->gfx.idle[d], px, match && !game->player.is_moving);
		sync_sprite(game->gfx.move[d], px, match && game->player.is_moving);
		d++;
	}
}
