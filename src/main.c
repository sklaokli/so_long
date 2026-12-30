/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	start_custom_map(t_game *game, int argc, char *argv[])
{
	const char	*path;
	int32_t		w;
	int32_t		h;

	path = parse_args(game, argc, argv);
	map_load(game, path);
	map_validate(game);
	map_check_path(game);
	w = game->map.width * TILE_SIZE;
	if (w < MIN_WIN_WIDTH)
		w = MIN_WIN_WIDTH;
	h = game->map.height * TILE_SIZE + HUD_HEIGHT;
	gfx_init_window(game, w, h);
	game->custom_map = true;
	game->level_idx = -1;
	game->gfx.offset.x = (w - game->map.width * TILE_SIZE) / 2;
	game->gfx.offset.y = HUD_HEIGHT;
	gfx_load_sprites(game);
	gfx_build_scene(game);
	coin_anim_init(game);
	enemy_init(game);
	game->state = STATE_PLAYING;
	hud_update(game);
}

int	main(int argc, char *argv[])
{
	t_game	game;

	game_init(&game);
	if (argc == 1)
	{
		gfx_init_window(&game, WIN_WIDTH, WIN_HEIGHT);
		menu_open(&game);
	}
	else
		start_custom_map(&game, argc, argv);
	mlx_key_hook(game.gfx.mlx, &game_key_hook, &game);
	mlx_loop_hook(game.gfx.mlx, &game_loop_hook, &game);
	mlx_loop(game.gfx.mlx);
	game_destroy(&game);
	return (EXIT_SUCCESS);
}
