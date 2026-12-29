/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   config.h                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/01/10 21:13:11 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CONFIG_H
# define CONFIG_H

# define GAME_TITLE			"so_long"
# define TILE_SIZE			32
# define MAX_MAP_WIDTH		121
# define MAX_MAP_HEIGHT		65

# define EMPTY_SPACE		'0'
# define WALL				'1'
# define COLLECTIBLE		'C'
# define EXIT				'E'
# define PLAYER				'P'
# define VISITED			'F'

# define EMPTY_SPACE_SRC	"./assets/object/empty_space.png"
# define WALL_SRC			"./assets/object/wall.png"
# define COLLECTIBLE_SRC	"./assets/object/collectible.png"
# define EXIT_HIDDEN_SRC	"./assets/object/exit_hidden.png"
# define EXIT_APPEAR_SRC	"./assets/object/exit_appear.png"

# define PLAYER_UP_SRC		"./assets/player/standing_up.png"
# define PLAYER_DOWN_SRC	"./assets/player/standing_down.png"
# define PLAYER_LEFT_SRC	"./assets/player/standing_left.png"
# define PLAYER_RIGHT_SRC	"./assets/player/standing_right.png"

# define ERR_PREFIX			"Error"
# define ERR_ARGS			"Usage: ./so_long <map.ber>"
# define ERR_EXT			"Map file must have a valid .ber extension"
# define ERR_OPEN			"Failed to open map file"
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

#endif
