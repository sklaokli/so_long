/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main_bonus.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	prepare_level(t_game *game, int argc, char *argv[])
{
	const char	*path;

	path = parse_args(game, argc, argv);
	map_load(game, path);
	map_validate(game);
	map_check_path(game);
}

int	main(int argc, char *argv[])
{
	t_game	game;

	game_init(&game, true);
	prepare_level(&game, argc, argv);
	gfx_init_window(&game, GAME_TITLE_BONUS);
	gfx_load_base_sprites(&game);
	gfx_load_bonus_sprites(&game);
	gfx_build_scene(&game);
	gfx_place_bonus_player(&game);
	enemy_init(&game);
	hud_update(&game);
	mlx_key_hook(game.gfx.mlx, &bonus_key_hook, &game);
	mlx_loop_hook(game.gfx.mlx, &bonus_loop_hook, &game);
	mlx_loop(game.gfx.mlx);
	game_destroy(&game);
	return (EXIT_SUCCESS);
}
