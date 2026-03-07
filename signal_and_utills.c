/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   signal_and_utills.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/29 19:02:05 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/29 19:02:10 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

int	g_status;

void	handle_sigint(int sig)
{
	if (sig == SIGINT)
	{
		g_status = 130;
		write(1, "\n", 1);
		rl_replace_line("", 0);
		rl_on_new_line();
		rl_redisplay();
	}
}

int	mini_exit_code(t_list *cmd)
{
	t_mini	*node;
	long	exit_code;
	int		flag;

	node = cmd->content;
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

int	mini_pwd(void)
{
	char	*buf;

	buf = getcwd(NULL, 0);
	ft_putendl_fd(buf, 1);
	free(buf);
	return (0);
}
