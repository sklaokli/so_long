/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   draw.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 21:42:58 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	draw_tile(mlx_t *mlx, mlx_image_t *image, t_point pos)
{
	mlx_image_to_window(mlx, image, pos.x * TILE_SIZE, pos.y * TILE_SIZE);
}

static void	draw_cell(t_game *game, t_point pos)
{
	char	tile;

	tile = game->map.grid[pos.y][pos.x];
	draw_tile(game->mlx, game->assets.empty_space.image, pos);
	if (tile == WALL)
		draw_tile(game->mlx, game->assets.wall.image, pos);
	else if (tile == COLLECTIBLE)
		draw_tile(game->mlx, game->assets.collectible.image, pos);
	else if (tile == EXIT)
		draw_tile(game->mlx, game->assets.exit_hidden.image, pos);
	else if (tile == PLAYER)
		draw_tile(game->mlx, game->assets.player_down.image, pos);
}

void	render_map(t_game *game)
{
	t_point	pos;

	pos.y = 0;
	while (pos.y < game->map.height)
	{
		pos.x = 0;
		while (pos.x < game->map.width)
		{
			draw_cell(game, pos);
			pos.x++;
		}
		pos.y++;
	}
}
