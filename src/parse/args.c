/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   args.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:10:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:10:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long.h"

static bool	has_ber_extension(const char *path)
{
	const char	*name;
	const char	*slash;
	const char	*ext;

	slash = ft_strrchr(path, '/');
	if (slash)
		name = slash + 1;
	else
		name = path;
	ext = ft_strrchr(name, '.');
	if (!ext || ext == name)
		return (false);
	return (ft_strncmp(ext, ".ber", 5) == 0);
}

void	parse_args(t_game *game, int argc, char *argv[])
{
	if (argc != 2 || ft_is_invalid_argv(argc, argv))
		exit_error(game, ERR_ARGS);
	if (!has_ber_extension(argv[1]))
		exit_error(game, ERR_EXT);
	game->file.path = argv[1];
}
