/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   reader.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 22:14:55 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static ssize_t	line_width(const char *line)
{
	ssize_t	width;

	if (!line)
		return (0);
	width = 0;
	while (line[width] && line[width] != '\n')
		width++;
	return (width);
}

static char	*strip_newline(const char *line)
{
	return (ft_substr(line, 0, line_width(line)));
}

static bool	append_line(t_game *game, char *line, bool *rect_ok)
{
	t_list	*node;
	ssize_t	width;

	node = ft_lstnew(line);
	if (!node)
		return (free(line), false);
	ft_lstadd_back(&game->file.lines, node);
	width = line_width(line);
	if (game->map.width == 0)
		game->map.width = width;
	if (width == 0 || width != game->map.width)
		*rect_ok = false;
	return (true);
}

void	read_map_file(t_game *game)
{
	char	*line;
	bool	rect_ok;

	game->file.fd = open(game->file.path, O_RDONLY);
	if (game->file.fd < 0)
		exit_error(game, ERR_OPEN);
	rect_ok = true;
	line = get_next_line(game->file.fd);
	while (line)
	{
		if (!append_line(game, line, &rect_ok))
			exit_error(game, ERR_ALLOC);
		line = get_next_line(game->file.fd);
	}
	close(game->file.fd);
	game->file.fd = -1;
	if (!game->file.lines)
		exit_error(game, ERR_EMPTY);
	game->map.height = ft_lstsize(game->file.lines);
	if (!rect_ok || game->map.width == 0)
		exit_error(game, ERR_RECT);
	if (game->map.width < 3 || game->map.height < 3
		|| game->map.width > MAX_MAP_WIDTH || game->map.height > MAX_MAP_HEIGHT)
		exit_error(game, ERR_SIZE);
}

void	build_grid(t_game *game)
{
	t_list	*node;
	ssize_t	i;

	game->map.grid = ft_calloc(game->map.height + 1, sizeof(char *));
	if (!game->map.grid)
		exit_error(game, ERR_ALLOC);
	node = game->file.lines;
	i = 0;
	while (node)
	{
		game->map.grid[i] = strip_newline(node->content);
		if (!game->map.grid[i])
			exit_error(game, ERR_ALLOC);
		node = node->next;
		i++;
	}
	ft_lstclear(&game->file.lines, free);
}
