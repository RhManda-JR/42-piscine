/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login <login@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:00:00 by login             #+#    #+#             */
/*   Updated: 2026/12/02 10:00:00 by login            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

static void	process(int fd)
{
	t_map		map;
	t_square	best;
	char		*content;
	long		size;

	map.grid = NULL;
	content = read_all(fd, &size);
	if (!content || !parse_map(content, size, &map) || !solve(&map, &best))
		ft_puterr();
	else
	{
		fill_square(&map, &best);
		print_map(&map);
	}
	free(map.grid);
	free(content);
}

int	main(int argc, char **argv)
{
	int	i;
	int	fd;

	if (argc == 1)
		process(0);
	i = 1;
	while (i < argc)
	{
		if (i > 1)
			write(1, "\n", 1);
		fd = open(argv[i], O_RDONLY);
		if (fd < 0)
			ft_puterr();
		else
		{
			process(fd);
			close(fd);
		}
		i++;
	}
	return (0);
}
