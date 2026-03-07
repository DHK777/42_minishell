/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   token_str.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/27 21:36:47 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:55:14 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

void	init_quote(t_quote *quote)
{
	quote->count = 0;
	quote->open = 0;
	quote->start = 0;
	quote->one = 0;
	quote->twe = 0;
}

static int	ft_count_words(const char *str, char *set, t_quote *quote)
{
	int	i;

	i = 0;
	while (str && str[i] != '\0')
	{
		if (!ft_strchr(set, str[i]))
		{
			quote->count++;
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
		while (ft_strchr(set, str[i]) && str[i] != '\0')
			i++;
		q->start = i;
		while ((!ft_strchr(set, str[i]) || q->open) && str[i] != '\0')
		{
			if (str[i] == '\'' && !q->twe)
				q->one = !q->one;
			else if (str[i] == '\"' && !q->one)
				q->twe = !q->twe;
			q->open = (q->one || q->twe);
			i++;
		}
		if (q->start >= (int)ft_strlen(str))
			tk[q->count++] = "\0";
		else
			tk[q->count++] = ft_substr(str, q->start, i - q->start);
	}
	return (tk);
}

char	**token_str(char const *output, char *set)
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
