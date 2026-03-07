/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   builtin_utils.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/13 23:51:49 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/29 19:00:39 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

int	mini_exit(t_list *cmd, int *is_exit)
{
	t_mini	*node;
	long	exit_code;
	int		flag;

	*is_exit = 1;
	node = cmd->content;
	ft_putstr_fd("exit\n", 1);
	if (!node->cmd_args || !node->cmd_args[1])
		return (0);
	flag = ft_atoi2(node->cmd_args[1], &exit_code);
	if (flag == -1)
	{
		ft_putstr_fd("minishell: exit: ", 2);
		ft_putstr_fd(node->cmd_args[1], 2);
		ft_putstr_fd(": numeric argument required\n", 2);
		return (255);
	}
	exit_code = (exit_code % 256 + 256) % 256;
	return (exit_code);
}

static int	cd_oldpwd(char	**cmds, t_shell *shell)
{
	char	*oldpwd;

	if (cmds[1] && cmds[1][0] == '-' && cmds[1][1] != '\0')
	{
		mini_perror(NDIR, cmds[1], 1);
		return (0);
	}
	else if (cmds[1] && ft_strncmp(cmds[1], "-", 1) == 0)
	{
		oldpwd = mini_getenv("OLDPWD", shell->envp, 6);
		if (!oldpwd)
		{
			g_status = 1;
			ft_putstr_fd("minishell: OLDPWD not set\n", 2);
			return (0);
		}
		g_status = (chdir(oldpwd) == -1);
		free(oldpwd);
		return (0);
	}
	return (1);
}

static void	cd_exec(char **cmds, char *h_dir, t_shell *shell)
{
	DIR		*dir;

	dir = NULL;
	if (!cd_oldpwd(cmds, shell))
		return ;
	if (cmds[1])
		dir = opendir(cmds[1]);
	if ((!cmds[1]) && h_dir && !h_dir[0])
	{
		g_status = 1;
		ft_putstr_fd("minishell: HOME not set\n", 2);
		return ;
	}
	if (h_dir && !cmds[1])
		g_status = (chdir(h_dir) == -1);
	if (cmds[1] && dir && access(cmds[1], F_OK) != -1)
		chdir(cmds[1]);
	else if (cmds[1] && access(cmds[1], F_OK) == -1)
		mini_perror(NDIR, cmds[1], 1);
	else if (cmds[1])
		mini_perror(NOT_DIR, cmds[1], 1);
	if (cmds[1] && dir)
		closedir(dir);
}

int	mini_cd(t_shell *shell)
{
	char	**cmds;
	char	**dir;
	char	*temp;

	g_status = 0;
	cmds = ((t_mini *)shell->cmds->content)->cmd_args;
	temp = mini_getenv("HOME", shell->envp, 4);
	if (!temp)
		temp = ft_strdup("");
	dir = ft_extend_matrix(NULL, temp);
	free(temp);
	temp = getcwd(NULL, 0);
	dir = ft_extend_matrix(dir, temp);
	free(temp);
	cd_exec(cmds, dir[0], shell);
	if (!g_status)
		shell->envp = mini_setenv("OLDPWD", dir[1], shell->envp, 6);
	temp = getcwd(NULL, 0);
	if (!temp)
		temp = ft_strdup("");
	dir = ft_extend_matrix(dir, temp);
	free(temp);
	shell->envp = mini_setenv("PWD", dir[2], shell->envp, 3);
	ft_free_matrix(&dir);
	return (g_status);
}

int	mini_unset(t_shell *shell)
{
	int		arg_i;
	int		env_i;
	char	**args;

	arg_i = 1;
	args = ((t_mini *)shell->cmds->content)->cmd_args;
	if (ft_matrixlen(args) >= 2)
	{
		while (args[arg_i])
		{
			if (find_env_var(args[arg_i], shell->envp, &env_i))
				ft_matrix_replace_in(&shell->envp, NULL, env_i);
			arg_i++;
		}
	}
	return (0);
}
