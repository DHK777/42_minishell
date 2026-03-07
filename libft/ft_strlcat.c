/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strlcat.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/28 20:23:20 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/09 22:23:07 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static void	ft_in(char *dest, const char *src, size_t i, size_t size)
{
	size_t	j;
	size_t	k;

	j = i;
	k = 0;
	while (j + 1 < size && ((char *)src)[k])
	{
		dest[j] = ((char *)src)[k];
		j++;
		k++;
	}
	dest[j] = 0;
}

size_t	ft_strlcat(char *dest, const char *src, size_t size)
{
	size_t	i;
	size_t	j;

	i = 0;
	j = 0;
	while (src[j])
		j++;
	while (dest[i])
	{
		if (i >= size)
			return (j + size);
		i++;
	}
	ft_in(dest, src, i, size);
	return (i + j);
}
