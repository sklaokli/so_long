/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 22:14:55 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static bool	is_border(t_map *map, ssize_t x, ssize_t y)
{
	return (y == 0 || y == map->height - 1
		|| x == 0 || x == map->width - 1);
}

static void	inspect_tile(t_game *game, t_point pos)
{
	char	tile;

	tile = game->map.grid[pos.y][pos.x];
	if (is_border(&game->map, pos.x, pos.y) && tile != WALL)
		exit_error(game, ERR_BORDER);
	if (tile == EMPTY_SPACE)
		game->map.object.count.empty_space++;
	else if (tile == WALL)
		game->map.object.count.wall++;
	else if (tile == COLLECTIBLE)
		game->map.object.count.collectible++;
	else if (tile == EXIT)
	{
		game->map.object.count.exit++;
		game->map.object.exit_point = pos;
	}
	else if (tile == PLAYER)
	{
		game->map.object.count.player++;
		game->player.current = pos;
	}
	else
		exit_error(game, ERR_CHAR);
}

static void	check_counts(t_game *game)
{
	t_count	*count;

	count = &game->map.object.count;
	if (count->exit != 1 || count->player != 1 || count->collectible < 1)
		exit_error(game, ERR_OBJECTS);
}

void	validate_map(t_game *game)
{
	t_point	pos;

	pos.y = 0;
	while (pos.y < game->map.height)
	{
		pos.x = 0;
		while (pos.x < game->map.width)
		{
			inspect_tile(game, pos);
			pos.x++;
		}
		pos.y++;
	}
	check_counts(game);
}
