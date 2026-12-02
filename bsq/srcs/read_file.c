/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   read_file.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login <login@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:00:00 by login             #+#    #+#             */
/*   Updated: 2026/12/02 10:00:00 by login            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static char	*grow(char *buf, long len, long *cap)
{
	char	*new_buf;
	long	i;

	new_buf = malloc(*cap * 2 + 1);
	if (new_buf)
	{
		i = 0;
		while (i < len)
		{
			new_buf[i] = buf[i];
			i++;
		}
	}
	free(buf);
	*cap = *cap * 2;
	return (new_buf);
}

char	*read_all(int fd, long *size)
{
	char	*buf;
	long	cap;
	long	ret;

	cap = 4096;
	*size = 0;
	ret = 1;
	buf = malloc(cap + 1);
	while (buf && ret > 0)
	{
		if (*size == cap)
			buf = grow(buf, *size, &cap);
		if (buf)
			ret = read(fd, buf + *size, cap - *size);
		if (buf && ret > 0)
			*size += ret;
	}
	if (buf && ret < 0)
	{
		free(buf);
		buf = NULL;
	}
	if (buf)
		buf[*size] = '\0';
	return (buf);
}
