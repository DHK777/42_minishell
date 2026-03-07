/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_str_sc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/06 17:20:56 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:57:58 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static int	ft_count_words(const char *str, char *set, t_quote *quote)
{
	int	i;

	i = 0;
	while (str && str[i] != '\0')
	{
		quote->count++;
		if (!ft_strchr(set, str[i]))
		{
			while ((!ft_strchr(set, str[i]) || quote->open) && str[i] != '\0')
			{
				if (str[i] == '\'' && !quote->twe)
					quote->one = !quote->one;
				else if (str[i] == '\"' && !quote->one)
					quote->twe = !quote->twe;
				quote->open = (quote->one || quote->twe);
				i++;
			}
			if (quote->open)
				return (-1);
		}
		else
			i++;
	}
	return (quote->count);
}

static char	**fill_tokens(char **tk, const char *str, char *set, t_quote *q)
{
	int	i;

	i = 0;
	while (str && str[i] != '\0')
	{
		q->start = i;
		if (!ft_strchr(set, str[i]))
		{
			while ((!ft_strchr(set, str[i]) || q->one || q->twe) && str[i])
			{
				if (str[i] == '\'' && !q->twe)
					q->one = !q->one;
				else if (str[i] == '\"' && !q->one)
					q->twe = !q->twe;
				q->open = (q->one || q->twe);
				i++;
			}
		}
		else
			i++;
		tk[q->count++] = ft_substr(str, q->start, i - q->start);
	}
	return (tk);
}

char	**token_str_sc(char const *output, char *set)
{
	char	**tokens;
	int		token_num;
	t_quote	quote;

	if (!output)
		return (NULL);
	init_quote(&quote);
	token_num = ft_count_words(output, set, &quote);
	if (token_num == -1)
		return (NULL);
	tokens = malloc(sizeof(char *) * (token_num + 1));
	if (tokens == NULL)
		return (NULL);
	init_quote(&quote);
	tokens = fill_tokens(tokens, output, set, &quote);
	tokens[token_num] = NULL;
	return (tokens);
}
