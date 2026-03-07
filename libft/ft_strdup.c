/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/29 17:21:15 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/06 19:56:16 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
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
