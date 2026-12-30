/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long.h                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_H
# define SO_LONG_H

# include <fcntl.h>
# include <stdbool.h>
# include <stdint.h>
# include <stdlib.h>
# include <unistd.h>
# include "MLX42/MLX42.h"
# include "config.h"
# include "types.h"

/* utils */
void		sl_bzero(void *dst, size_t n);
void		*sl_calloc(size_t count, size_t size);
void		*sl_memcpy(void *dst, const void *src, size_t n);
void		sl_free_grid(char **grid);
size_t		sl_strlen(const char *s);
int			sl_strncmp(const char *s1, const char *s2, size_t n);
const char	*sl_strrchr(const char *s, int c);
char		*sl_substr(const char *s, size_t start, size_t len);
char		*sl_append(char *dst, size_t dst_len, const char *src,
				size_t src_len);
void		sl_putstr_fd(const char *s, int fd);
void		sl_putendl_fd(const char *s, int fd);
void		sl_putnbr_fd(int32_t n, int fd);
void		sl_itoa_buf(int32_t n, char *buf);

/* map */
const char	*parse_args(t_game *game, int argc, char *argv[]);
void		map_load(t_game *game, const char *path);
void		map_validate(t_game *game);
void		map_check_path(t_game *game);

/* gfx */
void		gfx_init_window(t_game *game, int32_t width, int32_t height);
void		gfx_rebuild_backdrop(t_game *game);
mlx_image_t	*gfx_load_image(t_game *game, const char *path);
int32_t		gfx_place(t_game *game, mlx_image_t *img, t_point pos, int32_t z);
void		gfx_load_sprites(t_game *game);
void		gfx_clear_scene(t_game *game);
void		gfx_build_scene(t_game *game);
void		gfx_sync_player(t_game *game);
void		gfx_sync_player_px(t_game *game, t_point px, int32_t frame);
void		coin_anim_init(t_game *game);
void		coin_anim_update(t_game *game);
void		coin_anim_reset(t_game *game);
void		hud_update(t_game *game);

/* game */
void		game_init(t_game *game);
void		level_unload(t_game *game);
void		game_destroy(t_game *game);
void		game_die(t_game *game, const char *reason);
bool		game_try_move(t_game *game, t_dir dir);
void		game_key_hook(mlx_key_data_t key, void *param);
void		game_loop_hook(void *param);
void		game_restart(t_game *game);

/* menu */
const char	*level_path(int32_t idx);
const char	*level_name(int32_t idx);
void		level_start(t_game *game, const char *path, int32_t idx);
void		menu_open(t_game *game);
void		menu_render_text(t_game *game);
void		menu_key_hook(t_game *game, keys_t key);
void		menu_clear_text(t_game *game);

/* enemy */
void		enemy_init(t_game *game);
void		enemy_reset(t_game *game);
void		enemy_update(t_game *game);
bool		enemy_check_hit(t_game *game);

#endif
