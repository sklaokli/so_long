/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

static bool	has_ber_ext(const char *path)
{
	const char	*slash;
	const char	*name;
	const char	*ext;

	slash = sl_strrchr(path, '/');
	if (slash)
		name = slash + 1;
	else
		name = path;
	ext = sl_strrchr(name, '.');
	if (!ext || ext == name)
		return (false);
	return (sl_strncmp(ext, ".ber", 5) == 0);
}

const char	*parse_args(t_game *game, int argc, char **argv)
{
	if (argc != 2 || !argv[1] || !argv[1][0])
		game_die(game, ERR_ARGS);
	if (!has_ber_ext(argv[1]))
		game_die(game, ERR_EXT);
	return (argv[1]);
}
