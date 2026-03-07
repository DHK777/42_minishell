/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   custom_cmd.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/19 22:41:52 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 21:13:57 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static void	update_output(char ***matrix, int fd)
{
	char	**temp_m;
	char	*temp;
	char	*line;

	temp_m = NULL;
	line = NULL;
	while (1)
	{
		line = get_next_line(fd);
		if (!line)
			break ;
		temp = ft_strtrim(line, "\n");
		free(line);
		temp_m = ft_extend_matrix(temp_m, temp);
		free(temp);
	}
	ft_free_matrix(matrix);
	*matrix = temp_m;
}

static void	exec_child(int pipe_fd[2], char *path, char *args, char **envp)
{
	char	**command_args;

	close(pipe_fd[READ_END]);
	command_args = ft_split(args, ' ');
	dup2(pipe_fd[WRITE_END], STDOUT_FILENO);
	close(pipe_fd[WRITE_END]);
	if (access(path, F_OK) == 0)
		execve(path, command_args, envp);
	ft_free_matrix(&command_args);
	exit(1);
}

void	exec_get_output(char ***output, char *path, char *args, char **envp)
{	
	pid_t	pid;
	int		pipe_fd[2];

	if (pipe(pipe_fd) == -1)
	{
		mini_perror(PIPERR, NULL, 1);
		return ;
	}
	pid = fork();
	if (pid < 0)
	{
		mini_perror(FORKERR, NULL, 1);
		close(pipe_fd[READ_END]);
		close(pipe_fd[WRITE_END]);
		return ;
	}
	if (pid == 0)
		exec_child(pipe_fd, path, args, envp);
	close(pipe_fd[WRITE_END]);
	waitpid(pid, NULL, 0);
	update_output(output, pipe_fd[READ_END]);
	close(pipe_fd[READ_END]);
}
