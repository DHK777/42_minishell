/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_next_line_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/04/07 18:08:30 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/21 18:51:46 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "get_next_line.h"

size_t	ft_strlen1(const char *str)
{
	size_t	i;

	i = 0;
	while (str[i])
		i++;
	return (i);
}

char	*ft_strdup1(const char *s)
{
	char	*arr;
	int		i;
	int		j;

	i = 0;
	while (s[i])
		i++;
	arr = (char *)malloc(i + 1);
	if (!arr)
		return (0);
	j = 0;
	while (s[j])
	{
		arr[j] = ((char *)s)[j];
		j++;
	}
	arr[j] = 0;
	return (arr);
}

char	*ft_strjoin1(const char *s1, const char *s2)
{
	size_t	i;
	size_t	j;
	char	*str;

	if (*s1 == 0 && *s2 == 0)
		return (0);
	str = (char *)malloc(ft_strlen1(s1) + ft_strlen1(s2) + 1);
	if (!str)
		return (0);
	i = 0;
	while (s1[i])
	{
		str[i] = ((char *)s1)[i];
		i++;
	}
	j = 0;
	while (s2[j])
	{
		str[i + j] = ((char *)s2)[j];
		j++;
	}
	str[i + j] = 0;
	return (str);
}

char	*ft_error(char **save)
{
	free(*save);
	*save = NULL;
	return (*save);
}
