/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   game.h                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 20:39:15 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef GAME_H
# define GAME_H

# include "libft.h"
# include "map.h"

typedef struct s_file
{
	int			fd;
	const char	*path;
	t_list		*lines;
}	t_file;

typedef struct s_game
{
	mlx_t		*mlx;
	t_assets	assets;
	t_file		file;
	t_map		map;
	t_player	player;
}	t_game;

#endif
