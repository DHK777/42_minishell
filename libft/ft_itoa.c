/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/26 20:21:58 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/06 21:08:56 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_count(long go)
{
	int	count;

	count = 0;
	if (go == 0)
		return (1);
	if (go < 0)
		count++;
	while (go)
	{
		go = go / 10;
		count++;
	}
	return (count);
}

static char	*ft_result(char *arr, long go, int len)
{
	int	i;
	int	a;

	a = len - 1;
	i = a;
	while (i >= 0)
	{
		arr[i] = go % 10 + '0';
		go = go / 10;
		i--;
	}
	arr[a + 1] = 0;
	return (arr);
}

static char	*ne_ft_result(char *arr, long go, int len)
{
	int	i;
	int	a;

	arr[0] = '-';
	go = -go;
	a = len - 1;
	i = a;
	while (i >= 0)
	{
		arr[i + 1] = go % 10 + '0';
		go = go / 10;
		i--;
	}
	arr[a + 2] = 0;
	return (arr);
}

char	*ft_itoa(int n)
{
	long	go;
	int		len;
	char	*arr;

	go = n;
	len = ft_count(go);
	arr = (char *)malloc(len + 1);
	if (!arr)
		return (0);
	if (go > 0)
		arr = ft_result(arr, go, len);
	else if (go < 0)
		arr = ne_ft_result(arr, go, len - 1);
	else
	{
		arr[0] = '0';
		arr[1] = 0;
	}
	return (arr);
}
