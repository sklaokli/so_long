/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   validate.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static bool	is_border(t_map *map, int32_t x, int32_t y)
{
	return (x == 0 || y == 0 || x == map->width - 1 || y == map->height - 1);
}

static void	check_tile(t_game *game, t_point p)
{
	char	tile;

	tile = game->map.grid[p.y][p.x];
	if (is_border(&game->map, p.x, p.y) && tile != TILE_WALL)
		game_die(game, ERR_BORDER);
	if (tile == TILE_EMPTY || tile == TILE_WALL)
		return ;
	if (tile == TILE_COIN)
		game->map.coins++;
	else if (tile == TILE_EXIT)
	{
		game->map.exits++;
		game->map.exit_pos = p;
	}
	else if (tile == TILE_PLAYER)
	{
		game->map.players++;
		game->map.start = p;
		game->player.pos = p;
		game->player.prev = p;
	}
	else if (tile == TILE_ENEMY && game->bonus_mode)
		game->map.enemies++;
	else
		game_die(game, ERR_CHAR);
}

static void	alloc_coin_index(t_game *game)
{
	size_t	total;
	size_t	i;

	total = (size_t)game->map.width * (size_t)game->map.height;
	game->map.coin_idx = malloc(sizeof(int32_t) * total);
	if (!game->map.coin_idx)
		game_die(game, ERR_ALLOC);
	i = 0;
	while (i < total)
	{
		game->map.coin_idx[i] = -1;
		i++;
	}
}

void	map_validate(t_game *game)
{
	t_point	p;

	p.y = 0;
	while (p.y < game->map.height)
	{
		p.x = 0;
		while (p.x < game->map.width)
		{
			check_tile(game, p);
			p.x++;
		}
		p.y++;
	}
	if (game->map.players != 1 || game->map.exits != 1 || game->map.coins < 1)
		game_die(game, ERR_OBJECTS);
	alloc_coin_index(game);
}
