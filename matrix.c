/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   matrix.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 19:08:56 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:32:15 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	ft_matrixlen(char **m)
{
	int	i;

	i = 0;
	while (m && m[i])
		i++;
	return (i);
}

void	ft_free_matrix(char ***m)
{
	int	i;

	i = 0;
	while (m && m[0] && m[0][i])
	{
		free(m[0][i]);
		i++;
	}
	if (m)
	{
		free(m[0]);
		*m = NULL;
	}
}

char	**ft_dup_matrix(char **m)
{
	char	**out;
	int		len;
	int		i;

	i = 0;
	len = ft_matrixlen(m);
	out = malloc(sizeof(char *) * (len + 1));
	if (!out)
		return (NULL);
	while (m[i])
	{
		out[i] = ft_strdup(m[i]);
		if (!out[i])
		{
			ft_free_matrix(&out);
			return (NULL);
		}
		i++;
	}
	out[i] = NULL;
	return (out);
}

char	**ft_extend_matrix(char **m, char *newstr)
{
	char	**out;
	int		len;
	int		i;

	i = -1;
	out = NULL;
	if (!newstr)
		return (m);
	len = ft_matrixlen(m);
	out = malloc(sizeof(char *) * (len + 2));
	out[len + 1] = NULL;
	if (!out)
		return (m);
	while (++i < len)
	{
		out[i] = ft_strdup(m[i]);
		if (!out[i])
		{
			ft_free_matrix(&m);
			ft_free_matrix(&out);
		}
	}
	out[i] = ft_strdup(newstr);
	ft_free_matrix(&m);
	return (out);
}

char	**ft_matrix_replace_in(char ***big, char **small, int n)
{
	char	**temp_m;
	int		i;
	int		j;
	int		k;

	i = -1;
	j = -1;
	k = -1;
	if (!big || !*big || n < 0 || n >= ft_matrixlen(*big))
		return (NULL);
	temp_m = ft_calloc(ft_matrixlen(*big) + \
			ft_matrixlen(small), sizeof(char *));
	while (temp_m && big[0][++i])
	{
		if (i != n)
			temp_m[++k] = ft_strdup(big[0][i]);
		else
		{
			while (small && small[++j])
				temp_m[++k] = ft_strdup(small[j]);
		}
	}
	ft_free_matrix(big);
	*big = temp_m;
	return (*big);
}
