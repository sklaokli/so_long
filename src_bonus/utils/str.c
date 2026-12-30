/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   str.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

size_t	sl_strlen(const char *s)
{
	size_t	len;

	if (!s)
		return (0);
	len = 0;
	while (s[len])
		len++;
	return (len);
}

int	sl_strncmp(const char *s1, const char *s2, size_t n)
{
	size_t	i;

	i = 0;
	while (i < n && (s1[i] || s2[i]))
	{
		if (s1[i] != s2[i])
			return ((unsigned char)s1[i] - (unsigned char)s2[i]);
		i++;
	}
	return (0);
}

const char	*sl_strrchr(const char *s, int c)
{
	const char	*last;

	last = NULL;
	while (*s)
	{
		if (*s == (char)c)
			last = s;
		s++;
	}
	if ((char)c == '\0')
		return (s);
	return (last);
}

char	*sl_substr(const char *s, size_t start, size_t len)
{
	char	*out;

	out = malloc(len + 1);
	if (!out)
		return (NULL);
	sl_memcpy(out, s + start, len);
	out[len] = '\0';
	return (out);
}

char	*sl_append(char *dst, size_t dst_len, const char *src, size_t src_len)
{
	char	*out;

	out = malloc(dst_len + src_len + 1);
	if (!out)
	{
		free(dst);
		return (NULL);
	}
	if (dst && dst_len > 0)
		sl_memcpy(out, dst, dst_len);
	if (src && src_len > 0)
		sl_memcpy(out + dst_len, src, src_len);
	out[dst_len + src_len] = '\0';
	free(dst);
	return (out);
}
