/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   movement.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 21:01:27 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static bool	is_movable(t_map *map, ssize_t x, ssize_t y)
{
	if (x < 0 || y < 0 || x >= map->width || y >= map->height)
		return (false);
	return (map->grid[y][x] != WALL);
}

static void	handle_tile(t_game *game)
{
	t_point	cur;
	t_point	dst;

	cur = game->player.current;
	dst = game->player.target;
	if (game->map.grid[cur.y][cur.x] == EXIT)
		draw_tile(game->mlx, game->assets.exit_hidden.image, cur);
	else
		draw_tile(game->mlx, game->assets.empty_space.image, cur);
	if (game->map.grid[dst.y][dst.x] == COLLECTIBLE)
	{
		game->map.grid[dst.y][dst.x] = EMPTY_SPACE;
		game->player.collected++;
	}
	if (game->player.collected == game->map.object.count.collectible
		&& game->map.object.exit_status == EXIT_HIDDEN)
	{
		game->map.object.exit_status = EXIT_OPEN;
		draw_tile(game->mlx, game->assets.exit_appear.image,
			game->map.object.exit_point);
	}
}

static void	update_player(t_game *game, mlx_image_t *sprite)
{
	draw_tile(game->mlx, sprite, game->player.target);
	game->player.current = game->player.target;
	game->player.moves++;
	ft_putnbr_fd(game->player.moves, STDOUT_FILENO);
	ft_putchar_fd('\n', STDOUT_FILENO);
	if (game->map.object.exit_status == EXIT_OPEN
		&& game->player.current.x == game->map.object.exit_point.x
		&& game->player.current.y == game->map.object.exit_point.y)
	{
		ft_putendl_fd("You've won!", STDOUT_FILENO);
		mlx_close_window(game->mlx);
	}
}

void	move_player(t_game *game, ssize_t dx, ssize_t dy, mlx_image_t *sprite)
{
	game->player.target = game->player.current;
	game->player.target.x += dx;
	game->player.target.y += dy;
	if (!is_movable(&game->map, game->player.target.x, game->player.target.y))
	{
		draw_tile(game->mlx, sprite, game->player.current);
		return ;
	}
	handle_tile(game);
	update_player(game, sprite);
}
