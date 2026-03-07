/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_putnbr_fd.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/27 17:00:25 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/08 12:09:08 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	print_num(int fd, long go)
{
	char	arr[100];
	int		i;
	int		j;

	i = 0;
	while (go > 0)
	{
		arr[i] = go % 10 + '0';
		go = go / 10;
		i++;
	}
	j = i - 1;
	while (j >= 0)
	{
		write(fd, &arr[j], 1);
		j--;
	}
}

void	ft_putnbr_fd(int n, int fd)
{
	long	go;

	go = n;
	if (go == 0)
	{
		write(fd, "0", 1);
		return ;
	}
	if (go < 0)
	{
		write(fd, "-", 1);
		go = -go;
	}
	print_num(fd, go);
}
