/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   get_params.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/08 16:32:10 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/12/01 15:43:46 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

extern int	g_status;

int	get_fd(int oldfd, char *path, int r_w, int ow_ap)
{
	int	fd;

	if (oldfd > 2)
		close(oldfd);
	if (!path)
		return (-1);
	if (!r_w && access(path, F_OK) == -1)
		mini_perror(NDIR, path, 127);
	else if (!r_w && access(path, R_OK) == -1)
		mini_perror(NPERM, path, 126);
	else if (r_w && access(path, W_OK) == -1 && access(path, F_OK) == 0)
		mini_perror(NPERM, path, 126);
	if (r_w && ow_ap)
		fd = open(path, O_CREAT | O_WRONLY | O_APPEND, 0666);
	else if (r_w && !ow_ap)
		fd = open(path, O_CREAT | O_WRONLY | O_TRUNC, 0666);
	else if (!r_w && oldfd != -1)
		fd = open(path, O_RDONLY);
	else
		fd = oldfd;
	return (fd);
}

t_mini	*append_out(t_mini *node, char **args, int *i)
{
	char	*warn;
	int		r_w;
	int		ow_ap;

	r_w = 1;
	ow_ap = 1;
	warn = "minishell: syntax error near unexpected token `newline'";
	(*i)++;
	if (args[++(*i)])
		node->output_fd = get_fd(node->output_fd, args[*i], r_w, ow_ap);
	if (!args[*i] || node->output_fd == -1)
	{
		*i = -1;
		if (node->output_fd != -1)
		{
			ft_putendl_fd(warn, 2);
			g_status = 2;
		}
		else
			g_status = 1;
	}
	return (node);
}

t_mini	*redir_out(t_mini *node, char **args, int *i)
{
	char	*warn;
	int		r_w;
	int		ow_ap;

	r_w = 1;
	ow_ap = 0;
	warn = "minishell: syntax error near unexpected token `newline'";
	(*i)++;
	if (args[*i])
		node->output_fd = get_fd(node->output_fd, args[*i], r_w, ow_ap);
	if (!args[*i] || node->output_fd == -1)
	{
		*i = -1;
		if (node->output_fd != -1)
		{
			ft_putendl_fd(warn, 2);
			g_status = 2;
		}
		else
			g_status = 1;
	}
	return (node);
}

t_mini	*redir_in(t_mini *node, char **args, int *i)
{
	char	*warn;
	int		r_w;
	int		ow_ap;

	r_w = 0;
	ow_ap = 0;
	warn = "minishell: syntax error near unexpected token `newline'";
	(*i)++;
	if (args[*i])
		node->input_fd = get_fd(node->input_fd, args[*i], r_w, ow_ap);
	if (!args[*i] || node->input_fd == -1)
	{
		*i = -1;
		if (node->input_fd != -1)
		{
			ft_putendl_fd(warn, 2);
			g_status = 2;
		}
		else
			g_status = 1;
	}
	return (node);
}

t_mini	*here_doc(t_mini *node, char **args, int *i, t_shell *shell)
{
	char	*str[2];
	char	*eof[2];
	char	*warn;

	str[0] = NULL;
	str[1] = NULL;
	eof[0] = NULL;
	eof[1] = "minishell: warning: here-document delimited by end-of-file";
	warn = "minishell: syntax error near unexpected token `newline'";
	(*i)++;
	if (args[++(*i)])
	{
		eof[0] = args[*i];
		node->input_fd = get_here_doc(str, eof, shell);
	}
	if (!args[*i] || node->input_fd == -1)
	{
		*i = -1;
		if (node->input_fd != -1)
		{
			ft_putendl_fd(warn, 2);
			g_status = 2;
		}
	}
	return (node);
}
