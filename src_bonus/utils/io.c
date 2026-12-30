/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   io.c                                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: sklaokli <sklaokli@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/30 01:25:00 by sklaokli          #+#    #+#             */
/*   Updated: 2026/12/30 01:25:00 by sklaokli         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "so_long_bonus.h"

void	sl_putstr_fd(const char *s, int fd)
{
	ssize_t	ignored;

	if (!s)
		return ;
	ignored = write(fd, s, sl_strlen(s));
	(void)ignored;
}

void	sl_putendl_fd(const char *s, int fd)
{
	ssize_t	ignored;

	sl_putstr_fd(s, fd);
	ignored = write(fd, "\n", 1);
	(void)ignored;
}

static int32_t	num_len(int64_t val, int32_t n)
{
	int32_t	len;

	len = 1;
	if (n < 0)
		len++;
	while (val >= 10)
	{
		val /= 10;
		len++;
	}
	return (len);
}

void	sl_itoa_buf(int32_t n, char *buf)
{
	int64_t	val;
	int32_t	len;

	val = n;
	if (val < 0)
		val = -val;
	len = num_len(val, n);
	buf[len] = '\0';
	while (len > 0)
	{
		buf[--len] = (char)('0' + (val % 10));
		val /= 10;
	}
	if (n < 0)
		buf[0] = '-';
}

void	sl_putnbr_fd(int32_t n, int fd)
{
	char	buf[16];

	sl_itoa_buf(n, buf);
	sl_putstr_fd(buf, fd);
}
