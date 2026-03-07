/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   shell.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 20:56:20 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/12/01 15:12:26 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

static char	*get_home(t_shell shell)
{
	char	*pwd;
	char	*home;
	char	*temp;

	pwd = getcwd(NULL, 0);
	if (!pwd)
		pwd = ft_strdup("unknown");
	home = mini_getenv("HOME", shell.envp, 4);
	if (home && home[0] && ft_strnstr(pwd, home, ft_strlen(pwd)))
	{
		temp = pwd;
		pwd = ft_strjoin("~", &pwd[ft_strlen(home)]);
		free(temp);
	}
	free(home);
	temp = ft_strjoin_3(" ", pwd, " ");
	free(pwd);
	return (temp);
}

static char	*get_user(t_shell shell)
{
	char	**user;
	char	*result;

	user = NULL;
	exec_get_output(&user, "/usr/bin/whoami", "whoami", shell.envp);
	if (!user)
		user = ft_extend_matrix(user, "guest");
	result = ft_strdup(user[0]);
	ft_free_matrix(&user);
	return (result);
}

char	*mini_getshell(t_shell shell)
{
	char	*temp_user;
	char	*temp_home;
	char	*result;
	char	*temp;

	temp_user = get_user(shell);
	temp_home = get_home(shell);
	temp = ft_strjoin_3(temp_user, "@minishell", temp_home);
	free(temp_user);
	free(temp_home);
	result = ft_strjoin(temp, "$ ");
	free(temp);
	return (result);
}
