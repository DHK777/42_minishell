/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_export.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/26 21:27:50 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/29 20:52:41 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	print_envp(char **envp)
{
	int		env_i;
	char	*var;
	char	*value;
	int		equal_pos;

	env_i = 0;
	while (envp[env_i])
	{
		equal_pos = ft_strchr_i(envp[env_i], '=');
		var = ft_substr(envp[env_i], 0, equal_pos);
		value = ft_substr(envp[env_i], equal_pos + 1, \
				ft_strlen(envp[env_i]) - equal_pos - 1);
		if (value[0] == '\0')
			printf("declare -x %s\n", var);
		else if (envp[env_i][0] == '_')
		{
			env_i++;
			continue ;
		}	
		else
			printf("declare -x %s=\"%s\"\n", var, value);
		free(var);
		free(value);
		env_i++;
	}
}

static void	update_env_var(char *var, char *value, char ***envp)
{
	int	var_ex;
	int	i;

	i = 0;
	var_ex = find_env_var(var, *envp, &i);
	if (var_ex == 1)
	{
		free((*envp)[i]);
		(*envp)[i] = ft_strjoin_3(var, "=", value);
	}
	else if (!var_ex)
		*envp = mini_setenv(var, value, *envp, ft_strlen(var));
}

static void	export_exec(char *arg, char ***envp, int equal_pos, t_shell *shell)
{
	char	*var;
	char	*value;
	t_quote	quote;

	init_quote(&quote);
	if (equal_pos != -1)
	{
		var = ft_substr(arg, 0, equal_pos);
		value = ft_substr(arg, equal_pos + 1, ft_strlen(arg) - equal_pos - 1);
		value = expand_vars(value, -1, &quote, shell);
		value = expand_path(value, mini_getenv("HOME", shell->envp, 4));
	}
	else
	{
		var = ft_strdup(arg);
		value = ft_strdup("");
	}
	update_env_var(var, value, envp);
	free(var);
	free(value);
}

static int	expand_var_i(char *str, int pos)
{
	int	i;

	i = 0;
	if (pos == -1)
		pos = ft_strlen(str);
	while (i < pos)
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (i);
		i++;
	}
	return (-1);
}

int	mini_export(t_shell *shell)
{
	int		arg_i;
	char	**args;
	int		equal_pos;

	args = ((t_mini *)shell->cmds->content)->cmd_args;
	if (ft_matrixlen(args) >= 2)
	{
		arg_i = 0;
		while (args[++arg_i])
		{
			equal_pos = ft_strchr_i(args[arg_i], '=');
			if ((!ft_isalpha(args[arg_i][0]) && args[arg_i][0] != '_') \
					|| expand_var_i(args[arg_i], equal_pos) != -1)
			{
				ft_putstr_fd("minishell: not a valid identifier: ", 2);
				ft_putendl_fd(args[arg_i], 2);
				continue ;
			}
			export_exec(args[arg_i], &(shell->envp), equal_pos, shell);
		}
	}
	else
		print_envp(shell->envp);
	return (0);
}
