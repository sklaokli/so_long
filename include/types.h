/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   types.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef TYPES_H
# define TYPES_H

# include <stdbool.h>
# include <stdint.h>
# include "MLX42/MLX42.h"

typedef enum e_dir
{
	DIR_UP = 0,
	DIR_DOWN = 1,
	DIR_LEFT = 2,
	DIR_RIGHT = 3
}	t_dir;

typedef struct s_point
{
	int32_t	x;
	int32_t	y;
}	t_point;

typedef struct s_map
{
	char	**grid;
	int32_t	*coin_idx;
	int32_t	width;
	int32_t	height;
	int32_t	coins;
	int32_t	exits;
	int32_t	players;
	int32_t	enemies;
	t_point	start;
	t_point	exit_pos;
}	t_map;

typedef struct s_enemy
{
	t_point	start;
	t_point	pos;
	t_dir	dir;
}	t_enemy;

typedef struct s_player
{
	t_point	pos;
	t_dir	dir;
	int32_t	moves;
	int32_t	collected;
	double	anim_timer;
	double	move_timer;
	bool	is_moving;
}	t_player;

typedef struct s_gfx
{
	mlx_t		*mlx;
	mlx_image_t	*floor;
	mlx_image_t	*wall;
	mlx_image_t	*coin;
	mlx_image_t	*exit_closed;
	mlx_image_t	*exit_open;
	mlx_image_t	*idle[4];
	mlx_image_t	*move[4];
	mlx_image_t	*enemy[2];
	mlx_image_t	*hud;
}	t_gfx;

typedef struct s_bfs
{
	uint8_t	*vis;
	t_point	*queue;
	int32_t	head;
	int32_t	tail;
	int32_t	coins;
	int32_t	exits;
}	t_bfs;

typedef struct s_game
{
	t_map		map;
	t_player	player;
	t_gfx		gfx;
	t_enemy		*enemies;
	double		enemy_step_timer;
	double		enemy_anim_timer;
	int32_t		enemy_frame;
	bool		exit_unlocked;
	bool		bonus_mode;
	bool		won;
	bool		lost;
}	t_game;

#endif
