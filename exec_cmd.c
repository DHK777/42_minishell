/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   exec_cmd.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/15 16:09:30 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:13:28 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static char	*get_exec_path(char **env_path, char *cmds, char *exec_path)
{
	char	*temp;
	int		i;

	i = -1;
	exec_path = NULL;
	while (env_path && env_path[++i])
	{
		if (exec_path)
			free(exec_path);
		temp = ft_strjoin(env_path[i], "/");
		if (!temp)
			return (NULL);
		exec_path = ft_strjoin(temp, cmds);
		free(temp);
		if (!exec_path)
			return (NULL);
		if (access(exec_path, F_OK) == 0)
			break ;
	}
	if (!env_path || !env_path[i])
	{
		free(exec_path);
		return (NULL);
	}
	return (exec_path);
}

static DIR	*find_path(t_shell *shell, t_list *cmds, char ***s)
{
	t_mini	*node;
	DIR		*dir;
	char	*path;

	dir = NULL;
	node = cmds->content;
	if (node && node->cmd_args)
		dir = opendir(*node->cmd_args);
	if (node && node->cmd_args && ft_strchr(*node->cmd_args, '/') && !dir)
	{
		*s = ft_split(*node->cmd_args, '/');
		node->exec_path = ft_strdup(*node->cmd_args);
		free(node->cmd_args[0]);
		node->cmd_args[0] = ft_strdup(s[0][ft_matrixlen(*s) - 1]);
	}
	else if (!is_builtin(node) && node && node->cmd_args && !dir)
	{
		path = mini_getenv("PATH", shell->envp, 4);
		*s = ft_split(path, ':');
		free(path);
		node->exec_path = get_exec_path(*s, *node->cmd_args, node->exec_path);
		if (!node->exec_path || !node->cmd_args[0] || !node->cmd_args[0][0])
			mini_perror(NCMD, *node->cmd_args, 127);
	}
	return (dir);
}

void	check_cmd(t_shell *shell, t_list *cmds)
{
	t_mini	*node;
	DIR		*dir;
	char	**s_path;

	s_path = NULL;
	node = cmds->content;
	dir = find_path(shell, cmds, &s_path);
	if (!is_builtin(node) && node && node->cmd_args && dir)
		mini_perror(IS_DIR, *node->cmd_args, 126);
	else if (!is_builtin(node) && node && node->exec_path && \
		access(node->exec_path, F_OK) == -1)
		mini_perror(NDIR, node->exec_path, 127);
	else if (!is_builtin(node) && node && node->exec_path && \
		access(node->exec_path, X_OK) == -1)
		mini_perror(NPERM, node->exec_path, 126);
	if (dir)
		closedir(dir);
	ft_free_matrix(&s_path);
}

void	*exec_cmd(t_shell *shell, t_list *cmds, int *child_i)
{
	int		fd[2];

	check_cmd(shell, cmds);
	if (pipe(fd) == -1)
		return (mini_perror(PIPERR, NULL, 1));
	if (!check_to_fork(shell, cmds, fd, child_i))
		return (NULL);
	close(fd[WRITE_END]);
	if (cmds->next && !((t_mini *)cmds->next->content)->input_fd)
		((t_mini *)cmds->next->content)->input_fd = fd[READ_END];
	else
		close(fd[READ_END]);
	if (((t_mini *)cmds->content)->input_fd > 2)
		close(((t_mini *)cmds->content)->input_fd);
	if (((t_mini *)cmds->content)->output_fd > 2)
		close(((t_mini *)cmds->content)->output_fd);
	return (NULL);
}
