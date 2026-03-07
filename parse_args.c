/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse_args.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/26 22:42:05 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/30 18:46:27 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

static char	**expand_split(char **args, t_shell *shell)
{
	char	**subsplit;
	int		i;
	t_quote	quote;

	i = 0;
	while (args && args[i])
	{
		init_quote(&quote);
		args[i] = expand_vars(args[i], -1, &quote, shell);
		init_quote(&quote);
		args[i] = expand_path(args[i], mini_getenv("HOME", shell->envp, 4));
		subsplit = token_str_sc(args[i], "<|>");
		ft_matrix_replace_in(&args, subsplit, i);
		i += ft_matrixlen(subsplit) - 1;
		ft_free_matrix(&subsplit);
		i++;
	}
	return (args);
}

static void	*parse_args(char **args, t_shell *shell)
{
	int	is_exit;
	int	child_i;

	is_exit = 0;
	child_i = 0;
	shell->cmds = fill_nodes(expand_split(args, shell), -1, shell);
	if (!shell->cmds)
		return (shell);
	g_status = builtin(shell, shell->cmds, &is_exit, &child_i);
	while (child_i-- > 0)
	{
		waitpid(-1, &g_status, 0);
		if (WIFSIGNALED(g_status) && g_status == SIGINT)
			printf("\n");
	}
	if (!is_exit && g_status == 13)
		g_status = 0;
	if (g_status > 255)
		g_status = g_status / 255;
	if (args && is_exit)
	{
		ft_lstclear(&shell->cmds, free_content);
		return (NULL);
	}
	return (shell);
}

static void	set_last_cmd(t_shell *shell)
{
	t_mini	*cmds;
	char	*last_command;

	if (shell && shell->cmds)
	{
		cmds = shell->cmds->content;
		if (cmds && cmds->cmd_args && ft_lstsize(shell->cmds) == 1)
		{
			last_command = cmds->cmd_args[ft_matrixlen(cmds->cmd_args) - 1];
			shell->envp = mini_setenv("_", last_command, shell->envp, 1);
		}
		ft_lstclear(&shell->cmds, free_content);
	}
}

void	*check_args(char *output, t_shell *shell)
{
	char	**args;

	if (!output)
	{
		printf("exit\n");
		return (NULL);
	}
	if (output[0] != '\0')
		add_history(output);
	args = token_str(output, " , \t");
	free(output);
	if (!args)
	{
		mini_perror(QUOTE, NULL, 1);
		return ("");
	}
	shell = parse_args(args, shell);
	set_last_cmd(shell);
	return (shell);
}
