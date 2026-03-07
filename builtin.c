/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/12 18:40:26 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/29 19:11:41 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

static int	exec_builtin(char **a, t_shell *shell, t_list *cmds, int n)
{
	if (!cmds->next && a && !ft_strncmp(*a, "cd", n) && n == 2)
	{
		g_status = mini_cd(shell);
		return (1);
	}
	else if (!cmds->next && a && !ft_strncmp(*a, "export", n) && n == 6)
	{
		g_status = mini_export(shell);
		return (1);
	}
	else if (!cmds->next && a && !ft_strncmp(*a, "unset", n) && n == 5)
	{
		g_status = mini_unset(shell);
		return (1);
	}
	return (0);
}

int	builtin(t_shell *shell, t_list *cmds, int *is_exit, int *child_i)
{
	char	**a;
	int		n;

	a = ((t_mini *)cmds->content)->cmd_args;
	n = 0;
	if (a)
		n = ft_strlen(*a);
	if (exec_builtin(a, shell, cmds, n))
		return (g_status);
	else if (!cmds->next && a && !ft_strncmp(*a, "exit", n) && n == 4)
		g_status = mini_exit(cmds, is_exit);
	else
	{
		while (cmds)
		{
			if (a && !ft_strncmp(*a, "exit", n) && n == 4)
				g_status = mini_exit_code(cmds);
			signal(SIGINT, SIG_IGN);
			exec_cmd(shell, cmds, child_i);
			cmds = cmds->next;
		}
	}
	return (g_status);
}

int	is_builtin(t_mini *n)
{
	int		l;

	if (!n->cmd_args)
		return (0);
	if ((n->cmd_args && ft_strchr(*n->cmd_args, '/')) \
			|| (n->exec_path && ft_strchr(n->exec_path, '/')))
		return (0);
	l = ft_strlen(*n->cmd_args);
	if (!ft_strncmp(*n->cmd_args, "pwd", l) && l == 3)
		return (1);
	if (!ft_strncmp(*n->cmd_args, "env", l) && l == 3)
		return (1);
	if (!ft_strncmp(*n->cmd_args, "cd", l) && l == 2)
		return (1);
	if (!ft_strncmp(*n->cmd_args, "export", l) && l == 6)
		return (1);
	if (!ft_strncmp(*n->cmd_args, "unset", l) && l == 5)
		return (1);
	if (!ft_strncmp(*n->cmd_args, "echo", l) && l == 4)
		return (1);
	if (!ft_strncmp(*n->cmd_args, "exit", l) && l == 4)
		return (1);
	return (0);
}

static int	print_echo(char	**args, int i, int newline)
{
	while (args[i])
	{
		ft_putstr_fd(args[i], 1);
		if (args[i + 1])
			ft_putchar_fd(' ', 1);
		i++;
	}
	if (newline)
		ft_putchar_fd('\n', 1);
	return (0);
}

int	mini_echo(t_list *cmds)
{
	int		newline;
	int		i;
	int		j;
	char	**args;
	t_mini	*node;

	i = 1;
	newline = 1;
	node = cmds->content;
	args = node->cmd_args;
	while (args[i] && args[i][0] == '-' && args[i][1] == 'n')
	{
		j = 1;
		while (args[i][j] == 'n')
			j++;
		if (args[i][j] != '\0')
			break ;
		newline = 0;
		i++;
	}
	print_echo(args, i, newline);
	return (0);
}
