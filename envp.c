/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   envp.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/18 18:18:43 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:13:28 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

char	*mini_getenv(char *var, char **envp, int len)
{
	int	i;
	int	equal_pos;

	i = 0;
	if (len < 0)
		len = strlen(var);
	while (envp && envp[i])
	{
		equal_pos = ft_strchr_i(envp[i], '=');
		if (equal_pos == len && !ft_strncmp(envp[i], var, len))
			return (ft_substr(envp[i], len + 1, ft_strlen(envp[i])));
		i++;
	}
	return (NULL);
}

char	**mini_setenv(char *var, char *value, char **envp, int len)
{
	int		i;
	int		equal_pos;	
	char	*var_value;

	i = 0;
	var_value = ft_strjoin_3(var, "=", value);
	if (!var_value)
		return (envp);
	if (len < 0)
		len = ft_strlen(var);
	while (envp && envp[i])
	{
		equal_pos = ft_strchr_i(envp[i], '=');
		if (equal_pos == len && !ft_strncmp(envp[i], var, len))
		{
			free(envp[i]);
			envp[i] = var_value;
			return (envp);
		}
		i++;
	}
	envp = ft_extend_matrix(envp, var_value);
	free(var_value);
	return (envp);
}

int	find_env_var(char *var, char **envp, int *env_i)
{
	int	len;
	int	equal_pos;	

	len = ft_strlen(var);
	*env_i = 0;
	while (envp && envp[*env_i])
	{
		equal_pos = ft_strchr_i(envp[*env_i], '=');
		if (equal_pos == len && !ft_strncmp(envp[*env_i], var, len) \
			&& envp[*env_i][len] == '=')
			return (1);
		(*env_i)++;
	}
	return (0);
}
