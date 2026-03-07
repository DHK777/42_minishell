/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   trimming.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 21:16:13 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:59:25 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	trimming_len(char const *str)
{
	t_quote	quote;
	int		i;

	i = 0;
	init_quote(&quote);
	while (str && str[i])
	{
		if (str[i] == '\'' && !quote.twe)
			quote.one = !quote.one;
		else if (str[i] == '\"' && !quote.one)
			quote.twe = !quote.twe;
		if ((str[i] == '\"' && !quote.one) || (str[i] == '\'' && !quote.twe))
			quote.count++;
		i++;
	}
	if (quote.one || quote.twe)
		return (-1);
	return (quote.count);
}

static char	*trim_quote(char const *str, t_quote *quote)
{
	int		cur_i;
	int		trim_i;
	char	*trimmed;

	cur_i = 0;
	trim_i = -1;
	quote->count = trimming_len(str);
	if (!str || quote->count == -1)
		return (NULL);
	trimmed = malloc(sizeof(char) * (ft_strlen(str) - quote->count + 1));
	if (!trimmed)
		return (NULL);
	while (str[cur_i])
	{
		if (str[cur_i] == '\'' && !quote->twe)
			quote->one = !quote->one;
		else if (str[cur_i] == '\"' && !quote->one)
			quote->twe = !quote->twe;
		if ((str[cur_i] != '\"' || quote->one) && \
				(str[cur_i] != '\'' || quote->twe))
			trimmed[++trim_i] = str[cur_i];
		cur_i++;
	}
	trimmed[++trim_i] = '\0';
	return (trimmed);
}

char	**get_trimming(char **args)
{
	char	**temp_m;
	char	*temp;
	int		i;
	t_quote	quote;

	i = 0;
	temp_m = ft_dup_matrix(args);
	while (temp_m && temp_m[i])
	{
		init_quote(&quote);
		temp = trim_quote(temp_m[i], &quote);
		free(temp_m[i]);
		temp_m[i] = temp;
		i++;
	}
	return (temp_m);
}
