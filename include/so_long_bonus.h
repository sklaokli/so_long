/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   so_long_bonus.h                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 02:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef SO_LONG_BONUS_H
# define SO_LONG_BONUS_H

# include "so_long.h"

void	gfx_load_bonus_sprites(t_game *game);
void	gfx_place_bonus_player(t_game *game);
void	bonus_key_hook(mlx_key_data_t key, void *param);
void	bonus_loop_hook(void *param);
void	hud_update(t_game *game);
void	restart_level(t_game *game);
void	enemy_init(t_game *game);
void	enemy_reset(t_game *game);
void	enemy_update(t_game *game);
bool	enemy_check_hit(t_game *game);

#endif
