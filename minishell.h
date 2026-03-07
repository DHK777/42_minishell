/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   minishell.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dohyeki2 <dohyeki2@student.42gyeongsan.    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2024/10/25 20:44:01 by dohyeki2          #+#    #+#             */
/*   Updated: 2024/12/01 17:06:00 by dohyeki2         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef MINISHELL_H

# define MINISHELL_H

# include "libft/libft.h"
# include "get_next_line.h"
# include <stdio.h>
# include <fcntl.h>
# include <readline/readline.h>
# include <readline/history.h>
# include <signal.h>
# include <sys/wait.h>
# include <dirent.h>
# include <sys/ioctl.h>
# include <unistd.h>
# include <stdlib.h>

# define READ_END 0
# define WRITE_END 1

typedef struct s_shell
{
	t_list	*cmds;
	char	**envp;
	pid_t	pid;
}			t_shell;

typedef struct s_mini
{
	char	**cmd_args;
	char	*exec_path;
	int		input_fd;
	int		output_fd;
}			t_mini;

typedef struct s_quote
{
	int		count;
	int		open;
	int		start;
	int		one;
	int		twe;
}			t_quote;

typedef struct s_heredoc
{
	char	*line;
	char	*f_line;
	char	*eof;
	char	*eof_warn;
}		t_heredoc;

enum	e_mini_error
{
	QUOTE = 1,
	NDIR = 2,
	NPERM = 3,
	NCMD = 6,
	DUPERR = 7,
	FORKERR = 8,
	PIPERR = 9,
	PIPENDERR = 10,
	MEM = 11,
	IS_DIR = 12,
	NOT_DIR = 13,
};

int		mini_exit(t_list *cmd, int *is_exit);
int		mini_cd(t_shell *shell);
int		mini_export(t_shell *shell);
int		mini_unset(t_shell *shell);
int		builtin(t_shell *shell, t_list *cmds, int *is_exit, int *child_i);
int		is_builtin(t_mini *n);
int		mini_pwd(void);
int		mini_echo(t_list *cmds);
void	exec_get_output(char ***output, char *path, char *args, char **envp);
char	*mini_getenv(char *var, char **envp, int len);
char	**mini_setenv(char *var, char *value, char **envp, int len);
int		find_env_var(char *argv, char **envp, int *env_i);
void	*mini_perror(int err_type, char *param, int err);
void	free_content(void *content);
void	check_cmd(t_shell *shell, t_list *cmds);
void	*exec_cmd(t_shell *shell, t_list *cmds, int *child_i);
void	child_builtin(t_shell *shell, t_mini *node, int l, t_list *cmds);
void	*child_process(t_shell *shell, t_list *cmds, int fd[2]);
void	exec_fork(t_shell *shell, t_list *cmds, int fd[2]);
void	*check_to_fork(t_shell *shell, t_list *cmds, int fd[2], int *child_i);
char	*expand_vars(char *str, int i, t_quote *quote, t_shell *shell);
char	*expand_path(char *str, char *var);
t_list	*fill_nodes(char **args, int i, t_shell *shell);
int		get_here_doc(char *str[2], char *eof[2], t_shell *shell);
int		get_fd(int oldfd, char *path, int r_w, int ow_ap);
t_mini	*append_out(t_mini *node, char **args, int *i);
t_mini	*redir_out(t_mini *node, char **args, int *i);
t_mini	*redir_in(t_mini *node, char **args, int *i);
t_mini	*here_doc(t_mini *node, char **args, int *i, t_shell *shell);
int		ft_matrixlen(char **m);
void	ft_free_matrix(char ***m);
char	**ft_dup_matrix(char **m);
char	**ft_extend_matrix(char **m, char *newstr);
char	**ft_matrix_replace_in(char ***big, char **small, int n);
void	*check_args(char *output, t_shell *shell);
char	*mini_getshell(t_shell shell);
void	handle_sigint(int sig);
int		mini_exit_code(t_list *cmd);
char	**token_str_sc(char const *output, char *set);
void	init_quote(t_quote *quote);
char	**token_str(char const *output, char *set);
char	**get_trimming(char **args);
int		ft_strchr_i(const char *s, int c);
int		ft_strchars_i(const char *s, char *set);
char	*ft_strjoin_3(char *s1, char *s2, char *s3);
int		ft_atoi2(const char *nptr, long *nbr);
int		ft_putmatrix_fd(char **m, int nl, int fd);
void	free_envp(char **envp);
#endif
