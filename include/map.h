/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   map.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/09 22:46:16 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MAP_H
# define MAP_H

# include "MLX42/MLX42.h"
# include "player.h"

typedef struct s_sprite
{
	mlx_image_t		*image;
	mlx_texture_t	*texture;
}	t_sprite;

typedef enum e_exit_status
{
	EXIT_HIDDEN,
	EXIT_OPEN
}	t_exit_status;

typedef struct s_count
{
	ssize_t	empty_space;
	ssize_t	wall;
	ssize_t	collectible;
	ssize_t	exit;
	ssize_t	player;
}	t_count;

typedef struct s_assets
{
	t_sprite	empty_space;
	t_sprite	wall;
	t_sprite	collectible;
	t_sprite	exit_hidden;
	t_sprite	exit_appear;
	t_sprite	player_up;
	t_sprite	player_down;
	t_sprite	player_left;
	t_sprite	player_right;
}	t_assets;

typedef struct s_object
{
	t_count			count;
	t_point			exit_point;
	t_exit_status	exit_status;
}	t_object;

typedef struct s_map
{
	char		**grid;
	char		**tab;
	ssize_t		width;
	ssize_t		height;
	t_object	object;
}	t_map;

#endif
