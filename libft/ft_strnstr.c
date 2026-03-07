/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strnstr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/29 15:57:35 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/09 18:05:36 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	find_lit(const char *big, const char *lit, size_t i, size_t len)
{
	size_t	k;

	k = 0;
	while (big[i] == lit[k] && i < len && big[i] && lit[k])
	{
		k++;
		i++;
	}
	if (!lit[k])
		return (1);
	else
		return (0);
}

char	*ft_strnstr(const char *big, const char *lit, size_t len)
{
	size_t	i;

	i = 0;
	if (!lit[0])
		return ((char *)big);
	while (i < len && big[i])
	{
		if (find_lit(big, lit, i, len) != 0)
			return ((char *)big + i);
		i++;
	}
	return (0);
}
