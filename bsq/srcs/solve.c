/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   solve.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login <login@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:00:00 by login             #+#    #+#             */
/*   Updated: 2026/12/02 10:00:00 by login            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static int	min3(int a, int b, int c)
{
	if (b < a)
		a = b;
	if (c < a)
		a = c;
	return (a);
}

static void	fill_row(t_map *map, int i, int **dp, t_square *best)
{
	int	j;
	int	*prev;
	int	*cur;

	prev = dp[0];
	cur = dp[1];
	j = 0;
	while (j < map->cols)
	{
		if (map->grid[i][j] == map->obstacle)
			cur[j] = 0;
		else if (i == 0 || j == 0)
			cur[j] = 1;
		else
			cur[j] = 1 + min3(prev[j], cur[j - 1], prev[j - 1]);
		if (cur[j] > best->size)
		{
			best->size = cur[j];
			best->row = i;
			best->col = j;
		}
		j++;
	}
}

int	solve(t_map *map, t_square *best)
{
	int	*dp[2];
	int	*tmp;
	int	i;
	int	ok;

	best->size = 0;
	best->row = 0;
	best->col = 0;
	dp[0] = malloc(sizeof(int) * map->cols);
	dp[1] = malloc(sizeof(int) * map->cols);
	ok = (dp[0] != NULL && dp[1] != NULL);
	i = 0;
	while (ok && i < map->rows)
	{
		fill_row(map, i, dp, best);
		tmp = dp[0];
		dp[0] = dp[1];
		dp[1] = tmp;
		i++;
	}
	free(dp[0]);
	free(dp[1]);
	return (ok);
}

void	fill_square(t_map *map, t_square *best)
{
	int	i;
	int	j;

	i = best->row - best->size + 1;
	while (i <= best->row)
	{
		j = best->col - best->size + 1;
		while (j <= best->col)
		{
			map->grid[i][j] = map->full;
			j++;
		}
		i++;
	}
}
