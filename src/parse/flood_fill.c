/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   flood_fill.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 15:37:59 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static char	**dup_grid(char **grid, ssize_t height)
{
	char	**copy;
	ssize_t	i;

	copy = ft_calloc(height + 1, sizeof(char *));
	if (!copy)
		return (NULL);
	i = 0;
	while (i < height)
	{
		copy[i] = ft_strdup(grid[i]);
		if (!copy[i])
			return (ft_split_free(copy), NULL);
		i++;
	}
	return (copy);
}

static void	flood_fill(t_map *map, t_count *found, ssize_t row, ssize_t col)
{
	if (row < 0 || col < 0 || row >= map->height || col >= map->width)
		return ;
	if (map->tab[row][col] == VISITED || map->tab[row][col] == WALL)
		return ;
	if (map->tab[row][col] == COLLECTIBLE)
		found->collectible++;
	if (map->tab[row][col] == EXIT)
		found->exit++;
	if (map->tab[row][col] == PLAYER)
		found->player++;
	map->tab[row][col] = VISITED;
	flood_fill(map, found, row - 1, col);
	flood_fill(map, found, row + 1, col);
	flood_fill(map, found, row, col - 1);
	flood_fill(map, found, row, col + 1);
}

void	validate_path(t_game *game)
{
	t_count	found;

	ft_bzero(&found, sizeof(t_count));
	game->map.tab = dup_grid(game->map.grid, game->map.height);
	if (!game->map.tab)
		exit_error(game, ERR_ALLOC);
	flood_fill(&game->map, &found,
		game->player.current.y, game->player.current.x);
	ft_split_free(game->map.tab);
	game->map.tab = NULL;
	if (found.collectible != game->map.object.count.collectible
		|| found.exit != 1 || found.player != 1)
		exit_error(game, ERR_BLOCKED);
}
