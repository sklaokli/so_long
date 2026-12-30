/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   levels_bonus.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 03:00:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

const char	*level_path(int32_t idx)
{
	if (idx == 0)
		return ("maps/levels/01_minimal.ber");
	if (idx == 1)
		return ("maps/levels/03_basic.ber");
	if (idx == 2)
		return ("maps/levels/05_medium.ber");
	if (idx == 3)
		return ("maps/levels/08_intro_hall.ber");
	if (idx == 4)
		return ("maps/levels/09_crossroads.ber");
	if (idx == 5)
		return ("maps/levels/10_vertical_gauntlet.ber");
	if (idx == 6)
		return ("maps/levels/11_twin_courtyards.ber");
	if (idx == 7)
		return ("maps/levels/12_labyrinth.ber");
	return ("maps/levels/13_citadel_vault.ber");
}

const char	*level_name(int32_t idx)
{
	if (idx == 0)
		return ("01 - Minimal (Warm-up)");
	if (idx == 1)
		return ("02 - Basic Dungeon");
	if (idx == 2)
		return ("03 - Winding Halls");
	if (idx == 3)
		return ("04 - Intro Hall (Patrols)");
	if (idx == 4)
		return ("05 - Crossroads");
	if (idx == 5)
		return ("06 - Vertical Gauntlet");
	if (idx == 6)
		return ("07 - Twin Courtyards");
	if (idx == 7)
		return ("08 - The Labyrinth");
	return ("09 - Citadel Vault");
}

static void	compute_offset(t_game *game)
{
	int32_t	play_h;

	game->gfx.offset.x = (game->gfx.win_w - game->map.width * TILE_SIZE) / 2;
	play_h = game->gfx.win_h - HUD_HEIGHT;
	game->gfx.offset.y = HUD_HEIGHT
		+ (play_h - game->map.height * TILE_SIZE) / 2;
	if (game->gfx.offset.x < 0)
		game->gfx.offset.x = 0;
	if (game->gfx.offset.y < HUD_HEIGHT)
		game->gfx.offset.y = HUD_HEIGHT;
}

void	level_start(t_game *game, const char *path, int32_t idx)
{
	level_unload(game);
	game->level_idx = idx;
	game->custom_map = (idx < 0);
	map_load(game, path);
	map_validate(game);
	map_check_path(game);
	compute_offset(game);
	gfx_load_base_sprites(game);
	gfx_load_bonus_sprites(game);
	gfx_build_scene(game);
	gfx_place_bonus_player(game);
	coin_anim_init(game);
	enemy_init(game);
	game->state = STATE_PLAYING;
	hud_update(game);
}

void	menu_key_hook(t_game *game, keys_t key)
{
	if (key == MLX_KEY_ESCAPE)
	{
		mlx_close_window(game->gfx.mlx);
		return ;
	}
	if (key == MLX_KEY_UP || key == MLX_KEY_W)
	{
		game->menu_cursor = (game->menu_cursor + LEVEL_COUNT - 1) % LEVEL_COUNT;
		menu_render_text(game);
	}
	else if (key == MLX_KEY_DOWN || key == MLX_KEY_S)
	{
		game->menu_cursor = (game->menu_cursor + 1) % LEVEL_COUNT;
		menu_render_text(game);
	}
	else if (key == MLX_KEY_ENTER || key == MLX_KEY_SPACE)
		level_start(game, level_path(game->menu_cursor), game->menu_cursor);
}
