/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memmove.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/28 14:21:41 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/07 16:08:17 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memmove(void *dest, const void *source, size_t num)
{
	unsigned char	*buff1;
	unsigned char	*buff2;

	buff1 = (unsigned char *)dest;
	buff2 = (unsigned char *)source;
	if (num == 0)
		return (dest);
	if (dest <= source)
	{
		while (num--)
			*buff1++ = *buff2++;
	}
	else
	{
		buff1 += num;
		buff2 += num;
		while (num--)
			*--buff1 = *--buff2;
	}
	return (dest);
}
