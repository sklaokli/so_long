/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   window.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 21:42:58 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static void	load_sprite(t_game *game, t_sprite *sprite, const char *path)
{
	sprite->texture = mlx_load_png(path);
	if (!sprite->texture)
		exit_error(game, ERR_TEXTURE);
	sprite->image = mlx_texture_to_image(game->mlx, sprite->texture);
	mlx_delete_texture(sprite->texture);
	sprite->texture = NULL;
	if (!sprite->image)
		exit_error(game, ERR_TEXTURE);
}

void	init_assets(t_game *game)
{
	load_sprite(game, &game->assets.empty_space, EMPTY_SPACE_SRC);
	load_sprite(game, &game->assets.wall, WALL_SRC);
	load_sprite(game, &game->assets.collectible, COLLECTIBLE_SRC);
	load_sprite(game, &game->assets.exit_hidden, EXIT_HIDDEN_SRC);
	load_sprite(game, &game->assets.exit_appear, EXIT_APPEAR_SRC);
	load_sprite(game, &game->assets.player_up, PLAYER_UP_SRC);
	load_sprite(game, &game->assets.player_down, PLAYER_DOWN_SRC);
	load_sprite(game, &game->assets.player_left, PLAYER_LEFT_SRC);
	load_sprite(game, &game->assets.player_right, PLAYER_RIGHT_SRC);
}

void	init_mlx(t_game *game)
{
	game->mlx = mlx_init(game->map.width * TILE_SIZE,
			game->map.height * TILE_SIZE, GAME_TITLE, false);
	if (!game->mlx)
		exit_error(game, ERR_MLX);
	mlx_set_window_pos(game->mlx, 0, 0);
}
