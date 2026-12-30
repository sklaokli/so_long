/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 04:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include "so_long.h"

/* gfx_bonus */
void		gfx_rebuild_backdrop(t_game *game);
void		gfx_clear_scene(t_game *game);
void		gfx_load_bonus_sprites(t_game *game);
void		gfx_place_bonus_player(t_game *game);
void		coin_anim_init(t_game *game);
void		coin_anim_update(t_game *game);
void		coin_anim_reset(t_game *game);
void		hud_update(t_game *game);

/* game_bonus */
void		level_unload(t_game *game);
bool		bonus_try_move(t_game *game, t_dir dir);
void		bonus_key_hook(mlx_key_data_t key, void *param);
void		bonus_loop_hook(void *param);
void		bonus_restart(t_game *game);

/* menu_bonus */
const char	*level_path(int32_t idx);
const char	*level_name(int32_t idx);
void		level_start(t_game *game, const char *path, int32_t idx);
void		menu_open(t_game *game);
void		menu_render_text(t_game *game);
void		menu_key_hook(t_game *game, keys_t key);
void		menu_clear_text(t_game *game);

/* enemy_bonus */
void		enemy_init(t_game *game);
void		enemy_reset(t_game *game);
void		enemy_update(t_game *game);
bool		enemy_check_hit(t_game *game);

#endif
