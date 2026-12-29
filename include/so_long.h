/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/12/29 20:36:43 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <fcntl.h>
# include "libft.h"
# include "get_next_line.h"
# include "MLX42/MLX42.h"
# include "config.h"
# include "player.h"
# include "map.h"
# include "game.h"

/* parse */
void	parse_args(t_game *game, int argc, char *argv[]);
void	read_map_file(t_game *game);
void	build_grid(t_game *game);
void	validate_map(t_game *game);
void	validate_path(t_game *game);

/* render */
void	init_mlx(t_game *game);
void	init_assets(t_game *game);
void	draw_tile(mlx_t *mlx, mlx_image_t *image, t_point pos);
void	render_map(t_game *game);

/* game */
void	key_hook(mlx_key_data_t keydata, void *param);
void	move_player(t_game *game, ssize_t dx, ssize_t dy, mlx_image_t *sprite);

/* utils */
void	init_game(t_game *game);
void	destroy_game(t_game *game);
void	exit_error(t_game *game, const char *reason);

#endif
