/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   backdrop_bonus.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/31 03:00:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/31 03:00:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static void	paint_backdrop(mlx_image_t *bg, int32_t w, int32_t h)
{
	int32_t		x;
	int32_t		y;
	uint32_t	col;

	y = 0;
	while (y < h)
	{
		if (y < HUD_HEIGHT - 2)
			col = 0x15172AFF;
		else if (y < HUD_HEIGHT)
			col = 0x4A4F82FF;
		else
			col = 0x22253FFF;
		x = 0;
		while (x < w)
		{
			mlx_put_pixel(bg, x, y, col);
			x++;
		}
		y++;
	}
}

void	gfx_rebuild_backdrop(t_game *game)
{
	int32_t	idx;

	if (game->gfx.bg)
	{
		mlx_delete_image(game->gfx.mlx, game->gfx.bg);
		game->gfx.bg = NULL;
	}
	game->gfx.bg = mlx_new_image(game->gfx.mlx,
			game->gfx.win_w, game->gfx.win_h);
	if (!game->gfx.bg)
		game_die(game, ERR_IMAGE);
	paint_backdrop(game->gfx.bg, game->gfx.win_w, game->gfx.win_h);
	idx = mlx_image_to_window(game->gfx.mlx, game->gfx.bg, 0, 0);
	if (idx < 0)
		game_die(game, ERR_IMAGE);
	mlx_set_instance_depth(&game->gfx.bg->instances[idx], Z_BG);
}

static void	del_img(mlx_t *mlx, mlx_image_t **img)
{
	if (*img)
	{
		mlx_delete_image(mlx, *img);
		*img = NULL;
	}
}

void	menu_clear_text(t_game *game)
{
	int32_t	i;

	i = 0;
	while (i < MENU_MAX_LINES)
	{
		if (game->gfx.menu_txt[i])
		{
			mlx_delete_image(game->gfx.mlx, game->gfx.menu_txt[i]);
			game->gfx.menu_txt[i] = NULL;
		}
		i++;
	}
}

void	gfx_clear_scene(t_game *game)
{
	int32_t	i;

	if (!game->gfx.mlx)
		return ;
	menu_clear_text(game);
	del_img(game->gfx.mlx, &game->gfx.floor);
	del_img(game->gfx.mlx, &game->gfx.wall);
	del_img(game->gfx.mlx, &game->gfx.coin);
	game->gfx.coin_anim[0] = NULL;
	del_img(game->gfx.mlx, &game->gfx.exit_closed);
	del_img(game->gfx.mlx, &game->gfx.exit_open);
	del_img(game->gfx.mlx, &game->gfx.hud);
	i = 0;
	while (i < 4)
	{
		if (i > 0)
			del_img(game->gfx.mlx, &game->gfx.coin_anim[i]);
		del_img(game->gfx.mlx, &game->gfx.idle[i]);
		del_img(game->gfx.mlx, &game->gfx.walk0[i]);
		del_img(game->gfx.mlx, &game->gfx.walk1[i]);
		del_img(game->gfx.mlx, &game->gfx.enemy[i]);
		i++;
	}
}
