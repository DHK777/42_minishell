/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strtrim.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/02/26 16:48:10 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/03/06 20:14:42 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static int	ft_separ(char c, char const *set)
{
	int	i;

	i = 0;
	if (!c)
		return (1);
	while (set[i])
	{
		if (c == set[i])
			return (1);
		i++;
	}
	return (0);
}

static char	*ft_in(int start, int len, char const *s1)
{
	int		i;
	char	*str;

	str = (char *)malloc(len + 1);
	if (!str)
		return (0);
	i = 0;
	while (i < len)
		str[i++] = ((char *)s1)[start++];
	str[i] = 0;
	return (str);
}

char	*ft_strtrim(char const *s1, char const *set)
{
	int		start;
	int		end;
	int		len;

	len = ft_strlen(s1);
	start = 0;
	end = len - 1;
	while (s1[start] && ft_separ(s1[start], set) == 1)
	{
		start++;
		len--;
	}
	while (len >= 0 && ft_separ(s1[end--], set) == 1)
		len--;
	return (ft_in(start, len, s1));
}
