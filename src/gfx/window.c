/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 02:45:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	gfx_init_window(t_game *game, int32_t width, int32_t height)
{
	game->gfx.win_w = width;
	game->gfx.win_h = height;
	game->gfx.mlx = mlx_init(width, height, GAME_TITLE, false);
	if (!game->gfx.mlx)
		game_die(game, ERR_MLX);
	mlx_set_window_pos(game->gfx.mlx, 0, 0);
	gfx_rebuild_backdrop(game);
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

static void	load_actor_sprites(t_game *game)
{
	game->gfx.idle[DIR_UP] = gfx_load_image(game, SPR_IDLE_UP);
	game->gfx.idle[DIR_DOWN] = gfx_load_image(game, SPR_IDLE_DOWN);
	game->gfx.idle[DIR_LEFT] = gfx_load_image(game, SPR_IDLE_LEFT);
	game->gfx.idle[DIR_RIGHT] = gfx_load_image(game, SPR_IDLE_RIGHT);
	game->gfx.walk0[DIR_UP] = gfx_load_image(game, SPR_WALK0_UP);
	game->gfx.walk0[DIR_DOWN] = gfx_load_image(game, SPR_WALK0_DOWN);
	game->gfx.walk0[DIR_LEFT] = gfx_load_image(game, SPR_WALK0_LEFT);
	game->gfx.walk0[DIR_RIGHT] = gfx_load_image(game, SPR_WALK0_RIGHT);
	game->gfx.walk1[DIR_UP] = gfx_load_image(game, SPR_WALK1_UP);
	game->gfx.walk1[DIR_DOWN] = gfx_load_image(game, SPR_WALK1_DOWN);
	game->gfx.walk1[DIR_LEFT] = gfx_load_image(game, SPR_WALK1_LEFT);
	game->gfx.walk1[DIR_RIGHT] = gfx_load_image(game, SPR_WALK1_RIGHT);
	game->gfx.enemy[0] = gfx_load_image(game, SPR_ENEMY_0);
	game->gfx.enemy[1] = gfx_load_image(game, SPR_ENEMY_1);
	game->gfx.enemy[2] = gfx_load_image(game, SPR_ENEMY_2);
	game->gfx.enemy[3] = gfx_load_image(game, SPR_ENEMY_3);
}

void	gfx_load_sprites(t_game *game)
{
	game->gfx.floor = gfx_load_image(game, SPR_FLOOR);
	game->gfx.wall = gfx_load_image(game, SPR_WALL);
	game->gfx.coin = gfx_load_image(game, SPR_COIN);
	game->gfx.exit_closed = gfx_load_image(game, SPR_EXIT_CLOSED);
	game->gfx.exit_open = gfx_load_image(game, SPR_EXIT_OPEN);
	load_actor_sprites(game);
}
