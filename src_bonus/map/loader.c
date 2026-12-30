/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   loader.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static char	*read_fd_all(t_game *game, int fd, size_t *out_len)
{
	char	buf[READ_BUF_SIZE];
	char	*raw;
	ssize_t	n;

	raw = NULL;
	*out_len = 0;
	n = read(fd, buf, READ_BUF_SIZE);
	while (n > 0)
	{
		raw = sl_append(raw, *out_len, buf, (size_t)n);
		if (!raw)
		{
			close(fd);
			game_die(game, ERR_ALLOC);
		}
		*out_len += (size_t)n;
		n = read(fd, buf, READ_BUF_SIZE);
	}
	close(fd);
	if (n < 0)
	{
		free(raw);
		game_die(game, ERR_READ);
	}
	return (raw);
}

static bool	scan_row(const char *raw, size_t len, size_t *i, t_map *map)
{
	size_t	start;
	size_t	width;

	start = *i;
	while (*i < len && raw[*i] != '\n')
	{
		if (raw[*i] == '\0')
			return (false);
		(*i)++;
	}
	width = *i - start;
	if (width == 0 || width > MAX_MAP_WIDTH + 1)
		return (false);
	if (map->width == 0)
		map->width = (int32_t)width;
	else if ((int32_t)width != map->width)
		return (false);
	map->height++;
	if (*i < len && raw[*i] == '\n')
		(*i)++;
	return (true);
}

static bool	measure_raw(const char *raw, size_t len, t_map *map)
{
	size_t	i;

	if (len > 0 && raw[len - 1] == '\n')
		len--;
	if (len == 0 || raw[len - 1] == '\n')
		return (false);
	i = 0;
	while (i < len)
	{
		if (!scan_row(raw, len, &i, map))
			return (false);
	}
	return (map->height > 0 && map->width > 0);
}

static char	**split_rows(const char *raw, int32_t width, int32_t height)
{
	char	**grid;
	int32_t	y;
	size_t	stride;

	grid = sl_calloc((size_t)height + 1, sizeof(char *));
	if (!grid)
		return (NULL);
	stride = (size_t)width + 1;
	y = 0;
	while (y < height)
	{
		grid[y] = sl_substr(raw, (size_t)y * stride, (size_t)width);
		if (!grid[y])
		{
			sl_free_grid(grid);
			return (NULL);
		}
		y++;
	}
	return (grid);
}

void	map_load(t_game *game, const char *path)
{
	char	*raw;
	size_t	len;
	int		fd;

	fd = open(path, O_RDONLY);
	if (fd < 0)
		game_die(game, ERR_OPEN);
	raw = read_fd_all(game, fd, &len);
	if (!raw || len == 0)
		game_die(game, ERR_EMPTY);
	if (!measure_raw(raw, len, &game->map))
	{
		free(raw);
		game_die(game, ERR_RECT);
	}
	if (game->map.width < 3 || game->map.height < 3
		|| game->map.width > MAX_MAP_WIDTH || game->map.height > MAX_MAP_HEIGHT)
	{
		free(raw);
		game_die(game, ERR_SIZE);
	}
	game->map.grid = split_rows(raw, game->map.width, game->map.height);
	free(raw);
	if (!game->map.grid)
		game_die(game, ERR_ALLOC);
}
