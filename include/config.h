/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONFIG_H
# define CONFIG_H

# define GAME_TITLE			"Starbound Knight"
# define GAME_TITLE_BONUS	"Starbound Knight (Bonus)"

# define TILE_SIZE			32
# define HUD_HEIGHT			32
# define WIN_WIDTH			1120
# define WIN_HEIGHT			576
# define MIN_WIN_WIDTH		640
# define LEVEL_COUNT		9
# define MENU_MAX_LINES		14
# define MAX_MAP_WIDTH		121
# define MAX_MAP_HEIGHT		65
# define READ_BUF_SIZE		4096
# define MOVE_COOLDOWN		0.13
# define COIN_ANIM_TIME		0.16
# define ENEMY_STEP_TIME	0.34
# define ENEMY_ANIM_TIME	0.11

# define Z_BG				0
# define Z_FLOOR			1
# define Z_WALL				2
# define Z_EXIT				3
# define Z_COIN				4
# define Z_ENEMY			5
# define Z_PLAYER			6
# define Z_HUD				7

# define TILE_EMPTY			'0'
# define TILE_WALL			'1'
# define TILE_COIN			'C'
# define TILE_EXIT			'E'
# define TILE_PLAYER		'P'
# define TILE_ENEMY			'X'

# define SPR_FLOOR			"./textures/tiles/floor.png"
# define SPR_WALL			"./textures/tiles/wall.png"
# define SPR_EXIT_CLOSED	"./textures/tiles/exit_closed.png"
# define SPR_EXIT_OPEN		"./textures/tiles/exit_open.png"

# define SPR_COIN			"./textures/collectible/frame_0.png"
# define SPR_COIN_1			"./textures/collectible/frame_1.png"
# define SPR_COIN_2			"./textures/collectible/frame_2.png"
# define SPR_COIN_3			"./textures/collectible/frame_3.png"

# define SPR_IDLE_UP		"./textures/player/idle_up.png"
# define SPR_IDLE_DOWN		"./textures/player/idle_down.png"
# define SPR_IDLE_LEFT		"./textures/player/idle_left.png"
# define SPR_IDLE_RIGHT		"./textures/player/idle_right.png"

# define SPR_WALK0_UP		"./textures/player/walk0_up.png"
# define SPR_WALK0_DOWN		"./textures/player/walk0_down.png"
# define SPR_WALK0_LEFT		"./textures/player/walk0_left.png"
# define SPR_WALK0_RIGHT	"./textures/player/walk0_right.png"

# define SPR_WALK1_UP		"./textures/player/walk1_up.png"
# define SPR_WALK1_DOWN		"./textures/player/walk1_down.png"
# define SPR_WALK1_LEFT		"./textures/player/walk1_left.png"
# define SPR_WALK1_RIGHT	"./textures/player/walk1_right.png"

# define SPR_ENEMY_0		"./textures/enemy/frame_0.png"
# define SPR_ENEMY_1		"./textures/enemy/frame_1.png"
# define SPR_ENEMY_2		"./textures/enemy/frame_2.png"
# define SPR_ENEMY_3		"./textures/enemy/frame_3.png"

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
