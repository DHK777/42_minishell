/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   fill_node.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/11/07 19:50:37 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/11/25 20:31:26 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "minishell.h"

static t_mini	*mini_init(void)
{
	t_mini	*node;

	node = malloc(sizeof(t_mini));
	if (!node)
		return (NULL);
	node->cmd_args = NULL;
	node->exec_path = NULL;
	node->input_fd = STDIN_FILENO;
	node->output_fd = STDOUT_FILENO;
	return (node);
}

static t_list	*stop_fill(t_list *cmds, char **args, char **temp)
{
	ft_lstclear(&cmds, free_content);
	ft_free_matrix(&temp);
	ft_free_matrix(&args);
	return (NULL);
}

static t_mini	*get_params(t_mini *node, char **t[2], int *i, t_shell *shell)
{
	if (t[0][*i])
	{
		if (t[0][*i][0] == '>' && t[0][*i + 1] && t[0][*i + 1][0] == '>')
			node = append_out(node, t[1], i);
		else if (t[0][*i][0] == '>')
			node = redir_out(node, t[1], i);
		else if (t[0][*i][0] == '<' && t[0][*i + 1] && t[0][*i + 1][0] == '<')
			node = here_doc(node, t[1], i, shell);
		else if (t[0][*i][0] == '<')
			node = redir_in(node, t[1], i);
		else if (t[0][*i][0] != '|')
			node->cmd_args = ft_extend_matrix(node->cmd_args, t[1][*i]);
		else
		{
			mini_perror(PIPENDERR, NULL, 2);
			*i = -2;
		}
		return (node);
	}
	mini_perror(PIPENDERR, NULL, 2);
	*i = -2;
	return (node);
}

t_list	*fill_nodes(char **args, int i, t_shell *shell)
{
	t_list	*cmds;
	t_list	*current;
	char	**temp[2];

	cmds = NULL;
	temp[1] = get_trimming(args);
	while (args[++i])
	{
		if (i == 0 || (args[i][0] == '|' && args[i + 1] && args[i + 1][0]))
		{
			i = i + (args[i][0] == '|');
			ft_lstadd_back(&cmds, ft_lstnew(mini_init()));
			current = ft_lstlast(cmds);
		}
		temp[0] = args;
		current->content = get_params(current->content, temp, &i, shell);
		if (i < 0)
			return (stop_fill(cmds, args, temp[1]));
		if (!args[i])
			break ;
	}
	ft_free_matrix(&temp[1]);
	ft_free_matrix(&args);
	return (cmds);
}
