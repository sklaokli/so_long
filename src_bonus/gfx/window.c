/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	gfx_init_window(t_game *game, int32_t w, int32_t h, const char *title)
{
	game->gfx.win_w = w;
	game->gfx.win_h = h;
	game->gfx.mlx = mlx_init(w, h, title, false);
	if (!game->gfx.mlx)
		game_die(game, ERR_MLX);
	mlx_set_window_size(game->gfx.mlx, w + 1, h);
	mlx_set_window_size(game->gfx.mlx, w, h);
	mlx_set_window_pos(game->gfx.mlx, 0, 0);
}

mlx_image_t	*gfx_load_image(t_game *game, const char *path)
{
	mlx_texture_t	*tex;
	mlx_image_t		*img;

	tex = mlx_load_png(path);
	if (!tex)
		game_die(game, ERR_TEXTURE);
	img = mlx_texture_to_image(game->gfx.mlx, tex);
	mlx_delete_texture(tex);
	if (!img)
		game_die(game, ERR_TEXTURE);
	return (img);
}

int32_t	gfx_place(t_game *game, mlx_image_t *img, t_point pos, int32_t z)
{
	int32_t	idx;

	idx = mlx_image_to_window(game->gfx.mlx, img,
			game->gfx.offset.x + pos.x * TILE_SIZE,
			game->gfx.offset.y + pos.y * TILE_SIZE);
	if (idx < 0)
		game_die(game, ERR_IMAGE);
	mlx_set_instance_depth(&img->instances[idx], z);
	return (idx);
}

void	gfx_load_base_sprites(t_game *game)
{
	game->gfx.floor = gfx_load_image(game, SPR_FLOOR);
	game->gfx.wall = gfx_load_image(game, SPR_WALL);
	game->gfx.coin = gfx_load_image(game, SPR_COIN);
	game->gfx.exit_closed = gfx_load_image(game, SPR_EXIT_CLOSED);
	game->gfx.exit_open = gfx_load_image(game, SPR_EXIT_OPEN);
	game->gfx.idle[DIR_UP] = gfx_load_image(game, SPR_IDLE_UP);
	game->gfx.idle[DIR_DOWN] = gfx_load_image(game, SPR_IDLE_DOWN);
	game->gfx.idle[DIR_LEFT] = gfx_load_image(game, SPR_IDLE_LEFT);
	game->gfx.idle[DIR_RIGHT] = gfx_load_image(game, SPR_IDLE_RIGHT);
}

void	gfx_sync_player(t_game *game)
{
	t_point	px;

	px.x = game->player.pos.x * TILE_SIZE;
	px.y = game->player.pos.y * TILE_SIZE;
	gfx_sync_player_px(game, px, 0);
}
