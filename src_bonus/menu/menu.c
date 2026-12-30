/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   menu.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 03:00:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	put_line(t_game *game, int32_t slot, const char *txt, t_point pos)
{
	mlx_image_t	*img;

	img = mlx_put_string(game->gfx.mlx, txt, pos.x, pos.y);
	if (!img)
		game_die(game, ERR_IMAGE);
	mlx_set_instance_depth(&img->instances[0], Z_HUD);
	game->gfx.menu_txt[slot] = img;
}

static void	format_level_row(t_game *game, int32_t i, char *buf)
{
	const char	*name;
	size_t		p;

	p = 0;
	if (i == game->menu_cursor)
		sl_memcpy(buf, "> ", 2);
	else
		sl_memcpy(buf, "  ", 2);
	p += 2;
	if (game->cleared[i])
		sl_memcpy(buf + p, "[x] ", 4);
	else
		sl_memcpy(buf + p, "[ ] ", 4);
	p += 4;
	name = level_name(i);
	sl_memcpy(buf + p, name, sl_strlen(name) + 1);
}

void	menu_render_text(t_game *game)
{
	char	row[64];
	t_point	pos;
	int32_t	i;

	menu_clear_text(game);
	pos.x = 340;
	pos.y = 76;
	put_line(game, 0, "===  STARBOUND KNIGHT  ::  SELECT LEVEL  ===", pos);
	pos.x = 400;
	i = 0;
	while (i < LEVEL_COUNT)
	{
		format_level_row(game, i, row);
		pos.y = 132 + i * 36;
		put_line(game, i + 1, row, pos);
		i++;
	}
	pos.x = 345;
	pos.y = 486;
	put_line(game, LEVEL_COUNT + 1,
		"[UP/DOWN] Select    [ENTER] Play    [ESC] Quit", pos);
}

static void	draw_menu_decor(t_game *game)
{
	t_point	p;

	game->gfx.wall = gfx_load_image(game, SPR_WALL);
	game->gfx.idle[DIR_DOWN] = gfx_load_image(game, SPR_IDLE_DOWN);
	game->gfx.coin = gfx_load_image(game, SPR_COIN);
	game->gfx.enemy[0] = gfx_load_image(game, SPR_ENEMY_0);
	p.y = 0;
	while (++p.y < WIN_HEIGHT / TILE_SIZE)
	{
		p.x = -1;
		while (++p.x < WIN_WIDTH / TILE_SIZE)
			if (p.y == 1 || p.y == WIN_HEIGHT / TILE_SIZE - 1
				|| p.x == 0 || p.x == WIN_WIDTH / TILE_SIZE - 1)
				gfx_place(game, game->gfx.wall, p, Z_WALL);
	}
	p.y = 2;
	p.x = 8;
	gfx_place(game, game->gfx.idle[DIR_DOWN], p, Z_PLAYER);
	p.x = 9;
	gfx_place(game, game->gfx.coin, p, Z_COIN);
	p.x = 25;
	gfx_place(game, game->gfx.enemy[0], p, Z_ENEMY);
}

void	menu_open(t_game *game)
{
	level_unload(game);
	if (game->gfx.win_w != WIN_WIDTH || game->gfx.win_h != WIN_HEIGHT)
	{
		game->gfx.win_w = WIN_WIDTH;
		game->gfx.win_h = WIN_HEIGHT;
		mlx_set_window_size(game->gfx.mlx, WIN_WIDTH, WIN_HEIGHT);
		gfx_rebuild_backdrop(game);
	}
	game->state = STATE_MENU;
	game->gfx.offset.x = 0;
	game->gfx.offset.y = 0;
	draw_menu_decor(game);
	menu_render_text(game);
	hud_update(game);
}
