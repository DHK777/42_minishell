/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   expand.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/29 17:48:18 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/29 19:23:10 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

static int	expand_var_i(char *str)
{
	int	i;

	i = 0;
	if (!str)
		return (-2);
	while (str[i])
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (i);
		i++;
	}
	return (-1);
}

static char	*get_expand_var(char *var, t_shell *shell)
{
	char	*result;

	if (ft_strncmp(var, "$", ft_strlen(var)) == 0)
		result = ft_itoa(shell->pid);
	else if (ft_strncmp(var, "?", ft_strlen(var)) == 0)
		result = ft_itoa(g_status);
	else
	{
		result = mini_getenv(var, shell->envp, ft_strlen(var));
		if (!result)
			result = ft_strdup("");
	}
	return (result);
}

static char	*exec_expand_var(char *str, int i, t_shell *shell, int pos)
{
	char	*front;
	char	*var;
	char	*back;
	char	*result;
	char	*temp;

	if (ft_strchr("$?", str[i]) != 0)
		pos++;
	else
		pos = expand_var_i(&str[i]);
	if (pos == -1)
		pos = ft_strlen(str);
	front = ft_substr(str, 0, i - 1);
	var = ft_substr(str, i, pos);
	temp = get_expand_var(var, shell);
	back = ft_substr(str, i + pos, ft_strlen(str) - (i + pos));
	result = ft_strjoin_3(front, temp, back);
	free(front);
	free(back);
	free(var);
	free(temp);
	free(str);
	return (result);
}

char	*expand_vars(char *str, int i, t_quote *quote, t_shell *shell)
{
	char	*result;

	while (str && str[++i])
	{
		if (str[i] == '\'' && !quote->twe)
			quote->one = !quote->one;
		else if (str[i] == '\"' && !quote->one)
			quote->twe = !quote->twe;
		if (!quote->one && str[i] == '$' && str[i + 1])
		{
			if (ft_isalpha(str[i + 1]) || str[i + 1] == '_' \
					|| str[i + 1] == '?' || str[i + 1] == '$')
			{
				result = exec_expand_var(str, ++i, shell, 0);
				return (expand_vars(result, -1, quote, shell));
			}
		}
	}
	return (str);
}

char	*expand_path(char *str, char *var)
{
	char	*temp;

	if (str[0] == '~' && (str[1] == '\0' || str[1] == '/'))
	{
		temp = ft_substr(str, 1, ft_strlen(str));
		free(str);
		str = ft_strjoin(var, temp);
		free(temp);
		free(var);
		return (str);
	}
	free(var);
	return (str);
}
