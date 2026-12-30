/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bfs.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	bfs_push(t_map *map, t_bfs *bfs, int32_t x, int32_t y)
{
	int32_t	idx;

	if (x < 0 || y < 0 || x >= map->width || y >= map->height)
		return ;
	idx = y * map->width + x;
	if (bfs->vis[idx] || map->grid[y][x] == TILE_WALL)
		return ;
	bfs->vis[idx] = 1;
	bfs->queue[bfs->tail].x = x;
	bfs->queue[bfs->tail].y = y;
	bfs->tail++;
}

static void	bfs_run(t_map *map, t_bfs *bfs)
{
	t_point	cur;
	char	tile;

	bfs_push(map, bfs, map->start.x, map->start.y);
	while (bfs->head < bfs->tail)
	{
		cur = bfs->queue[bfs->head++];
		tile = map->grid[cur.y][cur.x];
		if (tile == TILE_COIN)
			bfs->coins++;
		else if (tile == TILE_EXIT)
			bfs->exits++;
		bfs_push(map, bfs, cur.x + 1, cur.y);
		bfs_push(map, bfs, cur.x - 1, cur.y);
		bfs_push(map, bfs, cur.x, cur.y + 1);
		bfs_push(map, bfs, cur.x, cur.y - 1);
	}
}

void	map_check_path(t_game *game)
{
	t_bfs	bfs;
	size_t	total;

	sl_bzero(&bfs, sizeof(t_bfs));
	total = (size_t)game->map.width * (size_t)game->map.height;
	bfs.vis = sl_calloc(total, sizeof(uint8_t));
	bfs.queue = sl_calloc(total, sizeof(t_point));
	if (!bfs.vis || !bfs.queue)
	{
		free(bfs.vis);
		free(bfs.queue);
		game_die(game, ERR_ALLOC);
	}
	bfs_run(&game->map, &bfs);
	free(bfs.vis);
	free(bfs.queue);
	if (bfs.coins != game->map.coins || bfs.exits != 1)
		game_die(game, ERR_BLOCKED);
}
