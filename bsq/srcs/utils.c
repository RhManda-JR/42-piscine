/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   utils.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: login <login@student.42.fr>                +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:00:00 by login             #+#    #+#             */
/*   Updated: 2026/12/02 10:00:00 by login            ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bsq.h"

int	ft_strlen(char *str)
{
	int	len;

	len = 0;
	while (str[len])
		len++;
	return (len);
}

void	ft_putstr(char *str)
{
	write(1, str, ft_strlen(str));
}

void	ft_puterr(void)
{
	ft_putstr("map error\n");
}

void	ft_write_all(char *str, long len)
{
	long	ret;

	while (len > 0)
	{
		ret = write(1, str, len);
		if (ret <= 0)
			return ;
		str += ret;
		len -= ret;
	}
}
