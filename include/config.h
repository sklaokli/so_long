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

# define Z_FLOOR			0
# define Z_WALL				1
# define Z_EXIT				2
# define Z_COIN				3
# define Z_PLAYER			4
# define Z_HUD				5

# define TILE_EMPTY			'0'
# define TILE_WALL			'1'
# define TILE_COIN			'C'
# define TILE_EXIT			'E'
# define TILE_PLAYER		'P'

# define SPR_FLOOR			"./assets/object/empty_space.png"
# define SPR_WALL			"./assets/object/wall.png"
# define SPR_COIN			"./assets/object/collectible.png"
# define SPR_EXIT_CLOSED	"./assets/object/exit_hidden.png"
# define SPR_EXIT_OPEN		"./assets/object/exit_appear.png"

# define SPR_IDLE_UP		"./assets/player/standing_up.png"
# define SPR_IDLE_DOWN		"./assets/player/standing_down.png"
# define SPR_IDLE_LEFT		"./assets/player/standing_left.png"
# define SPR_IDLE_RIGHT		"./assets/player/standing_right.png"

# define SPR_MOVE_UP		"./assets/player/moving_up.png"
# define SPR_MOVE_DOWN		"./assets/player/moving_down.png"
# define SPR_MOVE_LEFT		"./assets/player/moving_left.png"
# define SPR_MOVE_RIGHT		"./assets/player/moving_right.png"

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
