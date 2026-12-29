/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 22:15:27 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

void	destroy_game(t_game *game)
{
	if (game->file.fd >= 0)
	{
		close(game->file.fd);
		game->file.fd = -1;
	}
	if (game->file.lines)
		ft_lstclear(&game->file.lines, free);
	if (game->map.grid)
	{
		ft_split_free(game->map.grid);
		game->map.grid = NULL;
	}
	if (game->map.tab)
	{
		ft_split_free(game->map.tab);
		game->map.tab = NULL;
	}
	if (game->mlx)
	{
		mlx_terminate(game->mlx);
		game->mlx = NULL;
	}
}

void	exit_error(t_game *game, const char *reason)
{
	destroy_game(game);
	ft_putendl_fd(ERR_PREFIX, STDERR_FILENO);
	if (reason)
		ft_putendl_fd((char *)reason, STDERR_FILENO);
	exit(EXIT_FAILURE);
}
