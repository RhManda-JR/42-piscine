/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_map.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login <login@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:00:00 by login             #+#    #+#             */
/*   Updated: 2026/12/02 10:00:00 by login            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static int	line_len(char *line, t_map *map)
{
	int	len;

	len = 0;
	while (line[len] != '\n')
	{
		if (line[len] != map->empty && line[len] != map->obstacle)
			return (-1);
		len++;
	}
	return (len);
}

int	parse_map(char *content, long size, t_map *map)
{
	long	pos;
	int		i;
	int		len;

	pos = parse_header(content, map);
	if (pos == 0 || map->rows > size - pos)
		return (0);
	map->grid = malloc(sizeof(char *) * map->rows);
	if (!map->grid)
		return (0);
	i = 0;
	while (i < map->rows)
	{
		len = line_len(content + pos, map);
		if (len <= 0 || (i > 0 && len != map->cols))
			return (0);
		map->cols = len;
		map->grid[i] = content + pos;
		pos += len + 1;
		i++;
	}
	return (pos == size);
}
