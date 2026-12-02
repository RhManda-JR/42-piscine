/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_header.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login <login@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:00:00 by login             #+#    #+#             */
/*   Updated: 2026/12/02 10:00:00 by login            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static int	is_printable(char c)
{
	return (c >= 32 && c <= 126);
}

static int	check_chars(t_map *map)
{
	if (!is_printable(map->empty) || !is_printable(map->obstacle)
		|| !is_printable(map->full))
		return (0);
	if (map->empty == map->obstacle || map->empty == map->full
		|| map->obstacle == map->full)
		return (0);
	return (1);
}

static long	parse_number(char *str, long len)
{
	long	i;
	long	n;

	n = 0;
	i = 0;
	while (i < len)
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		n = n * 10 + (str[i] - '0');
		if (n > 2147483647)
			return (0);
		i++;
	}
	return (n);
}

long	parse_header(char *content, t_map *map)
{
	long	len;
	long	n;

	len = 0;
	while (content[len] && content[len] != '\n')
		len++;
	if (content[len] != '\n' || len < 4)
		return (0);
	map->empty = content[len - 3];
	map->obstacle = content[len - 2];
	map->full = content[len - 1];
	if (!check_chars(map))
		return (0);
	n = parse_number(content, len - 3);
	if (n == 0)
		return (0);
	map->rows = (int)n;
	return (len + 1);
}
