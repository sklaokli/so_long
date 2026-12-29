/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 22:14:45 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	init_level(t_game *game)
{
	read_map_file(game);
	build_grid(game);
	validate_map(game);
	validate_path(game);
}

static void	run_game(t_game *game)
{
	init_mlx(game);
	init_assets(game);
	render_map(game);
	mlx_key_hook(game->mlx, &key_hook, game);
	mlx_loop(game->mlx);
}

int	main(int argc, char *argv[])
{
	t_game	game;

	init_game(&game);
	parse_args(&game, argc, argv);
	init_level(&game);
	run_game(&game);
	destroy_game(&game);
	return (EXIT_SUCCESS);
}
