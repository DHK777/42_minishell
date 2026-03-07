/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/15 19:31:20 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/12/01 17:06:00 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

static void	mini_getpid(t_shell *shell)
{
	pid_t	pid;

	pid = fork();
	if (pid < 0)
	{
		mini_perror(FORKERR, NULL, 1);
		ft_free_matrix(&shell->envp);
		exit(1);
	}
	if (pid == 0)
	{
		ft_free_matrix(&shell->envp);
		exit(1);
	}
	waitpid(pid, NULL, 0);
	shell->pid = pid - 1;
}

static t_shell	init_vars(t_shell shell, char *str, char **argv)
{
	char	*num;

	str = getcwd(NULL, 0);
	shell.envp = mini_setenv("PWD", str, shell.envp, 3);
	free(str);
	str = mini_getenv("SHLVL", shell.envp, 5);
	if (!str || ft_atoi(str) <= 0)
		num = ft_strdup("1");
	else
		num = ft_itoa(ft_atoi(str) + 1);
	free(str);
	shell.envp = mini_setenv("SHLVL", num, shell.envp, 5);
	free(num);
	str = mini_getenv("PATH", shell.envp, 4);
	if (!str)
		shell.envp = mini_setenv("PATH", \
		"/usr/local/sbin:/usr/local/bin:/usr/bin:/bin", shell.envp, 4);
	free(str);
	str = mini_getenv("_", shell.envp, 1);
	if (!str)
		shell.envp = mini_setenv("_", argv[0], shell.envp, 1);
	free(str);
	return (shell);
}

static t_shell	init_shell(char **argv, char **envp)
{
	t_shell	shell;
	char	*str;
	int		i;

	str = NULL;
	i = 0;
	shell.cmds = NULL;
	shell.envp = ft_dup_matrix(envp);
	while (shell.envp[i])
		i++;
	if (i > 0)
	{
		free(shell.envp[i - 1]);
		shell.envp[i - 1] = NULL;
	}
	g_status = 0;
	mini_getpid(&shell);
	shell = init_vars(shell, str, argv);
	return (shell);
}

void	free_envp(char **envp)
{
	int	i;

	if (!envp)
		return ;
	i = 0;
	while (envp[i])
	{
		free(envp[i]);
		i++;
	}
	free(envp);
}

int	main(int argc, char **argv, char **envp)
{
	char	*str;
	char	*output;
	t_shell	shell;

	(void)argc;
	shell = init_shell(argv, envp);
	while (1)
	{
		signal(SIGINT, handle_sigint);
		signal(SIGQUIT, SIG_IGN);
		str = mini_getshell(shell);
		if (str || g_status != 130)
			output = readline(str);
		else
			output = readline("guest@minishell $ ");
		free(str);
		if (!check_args(output, &shell))
			break ;
	}
	free_envp(shell.envp);
	exit(g_status);
}
