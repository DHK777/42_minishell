/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_split.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/26 19:46:28 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/07 17:53:26 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	sepa(char const str, char c)
{
	if ((char)str == c || !str)
		return (1);
	return (0);
}

static int	str_size(char const *str, char c)
{
	int	i;
	int	count;

	i = 0;
	count = 0;
	if (sepa(str[0], c) == 0)
		count++;
	while (str[i])
	{
		if (sepa(str[i], c) == 1 && sepa(str[i + 1], c) == 0)
			count++;
		i++;
	}
	return (count);
}

static char	*in_str_mal(char *all_arr, char const *str, char c)
{
	int	i;
	int	a;

	i = 0;
	a = 0;
	while (sepa(str[i], c) == 0)
		i++;
	all_arr = (char *)malloc(i + 1);
	if (!all_arr)
		return (0);
	i = 0;
	while (sepa(str[i], c) == 0)
	{
		all_arr[a] = str[i];
		a++;
		i++;
	}
	all_arr[a] = 0;
	return (all_arr);
}

static char	**in_arr(char **all_arr, char const *str, char c)
{
	int	i;
	int	a;

	i = 0;
	a = 0;
	if (sepa(str[0], c) == 0)
	{
		all_arr[0] = in_str_mal(all_arr[0], str, c);
		if (!all_arr[a++])
			return (0);
		i++;
	}
	while (str[i])
	{
		if (sepa(str[i], c) == 1 && sepa(str[i + 1], c) == 0)
		{
			all_arr[a] = in_str_mal(all_arr[a], str + i + 1, c);
			if (!all_arr[a++])
				return (0);
		}
		i++;
	}
	all_arr[a] = 0;
	return (all_arr);
}

char	**ft_split(char const *s, char c)
{
	char	**all_arr;

	all_arr = (char **)malloc(sizeof(char *) *(str_size(s, c) + 1));
	all_arr = in_arr(all_arr, s, c);
	if (!all_arr)
	{
		while (*all_arr)
		{
			free(*all_arr);
			all_arr++;
		}
		free(all_arr);
		return (0);
	}
	return (all_arr);
}
