/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONFIG_H
# define CONFIG_H

# define GAME_TITLE			"so_long"
# define GAME_TITLE_BONUS	"so_long (bonus)"

# define TILE_SIZE			32
# define MAX_MAP_WIDTH		121
# define MAX_MAP_HEIGHT		65
# define READ_BUF_SIZE		4096
# define MOVE_COOLDOWN		0.12
# define ANIM_DURATION		0.07
# define ENEMY_STEP_TIME	0.35
# define ENEMY_ANIM_TIME	0.22

# define Z_FLOOR			0
# define Z_WALL				1
# define Z_EXIT				2
# define Z_COIN				3
# define Z_ENEMY			4
# define Z_PLAYER			5
# define Z_HUD				6

# define TILE_EMPTY			'0'
# define TILE_WALL			'1'
# define TILE_COIN			'C'
# define TILE_EXIT			'E'
# define TILE_PLAYER		'P'
# define TILE_ENEMY			'X'

# define SPR_FLOOR			"./textures/tiles/floor.png"
# define SPR_WALL			"./textures/tiles/wall.png"
# define SPR_COIN			"./textures/tiles/collectible.png"
# define SPR_EXIT_CLOSED	"./textures/tiles/exit_closed.png"
# define SPR_EXIT_OPEN		"./textures/tiles/exit_open.png"

# define SPR_IDLE_UP		"./textures/player/idle_up.png"
# define SPR_IDLE_DOWN		"./textures/player/idle_down.png"
# define SPR_IDLE_LEFT		"./textures/player/idle_left.png"
# define SPR_IDLE_RIGHT		"./textures/player/idle_right.png"

# define SPR_MOVE_UP		"./textures/player/move_up.png"
# define SPR_MOVE_DOWN		"./textures/player/move_down.png"
# define SPR_MOVE_LEFT		"./textures/player/move_left.png"
# define SPR_MOVE_RIGHT		"./textures/player/move_right.png"

# define SPR_ENEMY_0		"./textures/enemy/frame_0.png"
# define SPR_ENEMY_1		"./textures/enemy/frame_1.png"

# define ERR_PREFIX			"Error"
# define ERR_ARGS			"Usage: ./so_long <map.ber>"
# define ERR_EXT			"Map file must have a valid .ber extension"
# define ERR_OPEN			"Failed to open map file"
# define ERR_READ			"Failed to read map file"
# define ERR_EMPTY			"Map file is empty"
# define ERR_RECT			"Map must be rectangular with no empty lines"
# define ERR_SIZE			"Map dimensions are out of bounds"
# define ERR_BORDER			"Map must be enclosed by walls"
# define ERR_CHAR			"Map contains an invalid character"
# define ERR_OBJECTS		"Map must have 1 player, 1 exit, >= 1 collectible"
# define ERR_BLOCKED		"Map has unreachable collectibles or exit"
# define ERR_ALLOC			"Memory allocation failed"
# define ERR_MLX			"Failed to initialize MLX42"
# define ERR_TEXTURE		"Failed to load sprite texture"
# define ERR_IMAGE			"Failed to place sprite instance"

#endif
