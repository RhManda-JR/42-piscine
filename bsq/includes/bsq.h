/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bsq.h                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login <login@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:00:00 by login             #+#    #+#             */
/*   Updated: 2026/12/02 10:00:00 by login            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BSQ_H
# define BSQ_H

# include <unistd.h>
# include <stdlib.h>
# include <fcntl.h>

typedef struct s_map
{
	int		rows;
	int		cols;
	char	empty;
	char	obstacle;
	char	full;
	char	**grid;
}	t_map;

typedef struct s_square
{
	int	size;
	int	row;
	int	col;
}	t_square;

int		ft_strlen(char *str);
void	ft_putstr(char *str);
void	ft_puterr(void);
void	ft_write_all(char *str, long len);
char	*read_all(int fd, long *size);
long	parse_header(char *content, t_map *map);
int		parse_map(char *content, long size, t_map *map);
int		solve(t_map *map, t_square *best);
void	fill_square(t_map *map, t_square *best);
void	print_map(t_map *map);

#endif
