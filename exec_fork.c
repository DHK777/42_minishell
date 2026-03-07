/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_fork.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/16 17:56:07 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:50:22 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

void	child_builtin(t_shell *shell, t_mini *node, int l, t_list *cmds)
{
	signal(SIGINT, SIG_DFL);
	signal(SIGQUIT, SIG_DFL);
	if (!is_builtin(node) && node->cmd_args)
		execve(node->exec_path, node->cmd_args, shell->envp);
	else if (node->cmd_args && !ft_strncmp(*node->cmd_args, "pwd", l) \
		&& l == 3)
		g_status = mini_pwd();
	else if (is_builtin(node) && node->cmd_args && \
		!ft_strncmp(*node->cmd_args, "echo", l) && l == 4)
		g_status = mini_echo(cmds);
	else if (is_builtin(node) && node->cmd_args && \
		!ft_strncmp(*node->cmd_args, "env", l) && l == 3)
	{
		ft_putmatrix_fd(shell->envp, 1, 1);
		g_status = 0;
	}
}

static void	*child_redir(t_list *cmds, int fd[2])
{
	t_mini	*node;

	node = cmds->content;
	if (node->input_fd != STDIN_FILENO)
	{
		if (dup2(node->input_fd, STDIN_FILENO) == -1)
			return (mini_perror(DUPERR, NULL, 1));
		close(node->input_fd);
	}
	if (node->output_fd != STDOUT_FILENO)
	{
		if (dup2(node->output_fd, STDOUT_FILENO) == -1)
			return (mini_perror(DUPERR, NULL, 1));
		close(node->output_fd);
	}
	else if (cmds->next && dup2(fd[WRITE_END], STDOUT_FILENO) == -1)
		return (mini_perror(DUPERR, NULL, 1));
	close(fd[WRITE_END]);
	return ("");
}

void	*child_process(t_shell *shell, t_list *cmds, int fd[2])
{
	t_mini	*node;
	int		l;

	node = cmds->content;
	l = 0;
	if (node->cmd_args)
		l = ft_strlen(*node->cmd_args);
	child_redir(cmds, fd);
	close(fd[READ_END]);
	child_builtin(shell, node, l, cmds);
	ft_lstclear(&shell->cmds, free_content);
	exit(g_status);
}

void	exec_fork(t_shell *shell, t_list *cmds, int fd[2])
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		close(fd[READ_END]);
		close(fd[WRITE_END]);
		mini_perror(FORKERR, NULL, 1);
	}
	else if (!pid)
		child_process(shell, cmds, fd);
}

void	*check_to_fork(t_shell *shell, t_list *cmds, int fd[2], int *child_i)
{
	t_mini	*node;
	DIR		*dir;

	node = cmds->content;
	dir = NULL;
	if (node->cmd_args)
		dir = opendir(*node->cmd_args);
	if (node->input_fd == -1 || node->output_fd == -1)
		return (NULL);
	if ((node->exec_path && access(node->exec_path, X_OK) == 0) \
			|| is_builtin(node))
	{
		exec_fork(shell, cmds, fd);
		(*child_i)++;
	}
	else if (!is_builtin(node) && ((node->exec_path && \
			!access(node->exec_path, F_OK)) || dir))
		g_status = 126;
	else if (!is_builtin(node) && node->cmd_args)
		g_status = 127;
	if (dir)
		closedir(dir);
	return ("");
}
