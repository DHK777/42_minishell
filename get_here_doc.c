/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_here_doc.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/09 16:34:35 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/12/01 17:06:00 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

static int	exec_ghs(char *str[2], char *eof[2], t_shell *shell, size_t len)
{
	char	*temp;
	t_quote	quote;

	str[0] = readline("> ");
	if (!str[0])
	{
		printf("%s (wanted `%s\')\n", eof[1], eof[0]);
		return (0);
	}
	if (len == ft_strlen(str[0]) && ft_strncmp(str[0], eof[0], len) == 0)
		return (0);
	init_quote(&quote);
	str[0] = expand_vars(str[0], -1, &quote, shell);
	temp = str[0];
	str[0] = ft_strjoin(str[0], "\n");
	free(temp);
	temp = str[1];
	str[1] = ft_strjoin(str[1], str[0]);
	free(temp);
	free(str[0]);
	return (1);
}

static char	*get_here_str(char *str[2], char *eof[2], t_shell *shell)
{
	size_t	len;

	len = ft_strlen(eof[0]);
	while (g_status != 130)
	{
		if (!exec_ghs(str, eof, shell, len))
			break ;
	}
	return (str[1]);
}

static void	hd_child(int fd[2], char *str[2], char *eof[2], t_shell *shell)
{
	signal(SIGINT, SIG_DFL);
	close(fd[READ_END]);
	str[1] = get_here_str(str, eof, shell);
	if (str[1])
	{
		write(fd[WRITE_END], str[1], ft_strlen(str[1]));
		free(str[1]);
	}
	close(fd[WRITE_END]);
	if (g_status == 130)
	{
		ft_lstclear(&shell->cmds, free_content);
		free_envp(shell->envp);
		exit(130);
	}
	else
	{
		ft_lstclear(&shell->cmds, free_content);
		free_envp(shell->envp);
		exit(0);
	}
}

static int	hd_parent(int fd[2], pid_t pid)
{
	int	status;

	close(fd[WRITE_END]);
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	if (WIFSIGNALED(status))
	{
		g_status = 130;
		close(fd[READ_END]);
		printf("> \n");
		return (-1);
	}
	signal(SIGINT, handle_sigint);
	return (fd[READ_END]);
}

int	get_here_doc(char *str[2], char *eof[2], t_shell *shell)
{
	int		fd[2];
	pid_t	pid;

	g_status = 0;
	if (pipe(fd) == -1)
	{
		mini_perror(PIPERR, NULL, 1);
		return (-1);
	}
	pid = fork();
	if (pid == -1)
	{
		mini_perror(FORKERR, NULL, 1);
		close(fd[READ_END]);
		close(fd[WRITE_END]);
		return (-1);
	}
	if (pid == 0)
		hd_child(fd, str, eof, shell);
	return (hd_parent(fd, pid));
}
