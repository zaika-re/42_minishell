#ifndef MINISHELL_H
# define MINISHELL_H
# define _POSIX_C_SOURCE 200809L
# include "../libft/libft.h"
# include "message.h"
# include <errno.h>
# include <fcntl.h>
# include <readline/history.h>
# include <readline/readline.h>
# include <signal.h>
# include <stdbool.h>
# include <stdlib.h>
# include <sys/stat.h>
# include <sys/types.h>
# include <sys/wait.h>
# include <unistd.h>

typedef enum e_token_type
{
	WORD,
	PIPE,
	REDIR_IN,
	REDIR_OUT,
	HEREDOC,
	APPEND,
}					t_type;

typedef struct s_token
{
	t_type			type;
	char			*content;
	int				index;
	bool			expand_body;
	struct s_token	*next;
}					t_token;

typedef struct s_redir
{
	t_type			type;
	char			*file;
	struct s_redir	*next;
}					t_redir;

typedef struct s_cmd
{
	char			**argv;
	t_redir			*redirs;
	struct s_cmd	*next;
}					t_cmd;

typedef struct s_minishell
{
	t_token			*list;
	t_cmd			*ast;
	char			*line;
	int				i;
	char			quote;
	int				exit_status;

	char			**envp;
	char			**all_path;
	pid_t			*pid;
	int				stdin_save;
	int				stdout_save;
	int				fd_pipe[2];
	int				fd_temp;
}					t_minishell;

/**************************       0_utils       ************************/
int					ft_strcmp(const char *str1, const char *str2);
void				ft_init(t_minishell *minishell, char **envp);
void				ft_error(char *str, int fd, int exit_status,
						t_minishell *mini);
void				ft_error_exit(char *str, int fd, int exit_status);
int					ft_is_redir(int type);
void				ft_remove_empty_args(char **argv);
int					ft_count_args(char **argv);
int					count_cmds(t_cmd *cmd);

/**************************       1_lexer       ***********************/
void				ft_lexer(t_minishell *minishell);
int					ft_is_space(char c);
int					ft_is_op(char *line, t_minishell *minishell);
void				ft_add_token(t_type type, char *symbol,
						t_minishell *minishell);
void				ft_lst_token_add_back(t_token *token,
						t_minishell *minishell);
char				*ft_extract_word(t_minishell *minishell);

/**************************       2_expander       *******************/
void				ft_expander(t_minishell *minishell);
void				ft_cleanup_quotes(t_token *token);
char				*ft_append_str(char *base, char *append);
char				*ft_append_char(char *base, char c);
void				ft_expand_var_in_token(t_token *token, t_minishell *mini);

/**************************       3_parser       *********************/
int					ft_parser(t_minishell *minishell);
int					ft_handle_heredoc(t_token *delimiter, t_redir *redir,
						t_minishell *mini);
int					redir_heredoc(t_minishell *mini, t_cmd *cmd, t_token *token,
						t_redir *redir);
int					parse_create_cmd(t_minishell *mini, t_cmd **current,
						t_token *token);
void				ft_fill_cmd_args(t_cmd *cmd, t_token *token);
t_cmd				*ft_create_command(t_minishell *mini);

/**************************       4_executer       *******************/
void				ft_exec_simple(t_minishell *mini);
void				exec(t_cmd *cmd, t_minishell *mini);
int					exec_builtin(t_minishell *mini, t_cmd *current);
void				ft_exec_simple(t_minishell *mini);
char				*ft_get_env(char **envp, char *key);
char				*ft_get_env2(t_minishell *mini, char *key);
char				**ft_copy_env(char **envp);
int					update_env_var(t_minishell *mini, char *key, char *value);
int					add_env_var(t_minishell *mini, char *new_str);
int					remove_env_var(t_minishell *mini, char *key);
void				handle_sigint(int sig);
void				signal_setup(void);
char				*get_path(t_minishell *mini, char *cmd);
void				ft_loop(t_minishell *mini);
void				waitpids(t_minishell *mini, int i);
void				waitsolo(int pid, t_minishell *mini);
char				**ft_path(t_minishell *mini);
void				clean_path(t_minishell *mini);
int					waitheredoc(int pid, t_minishell *mini);
int					is_path(char *str);
int					fd_preparation(t_cmd *cmd);
int					valid_env(char *str);
int					is_builtins(char *str);
int					ft_env_len(char **envp);
char				has_open_quote(char *str);
char				*get_prompt_line(void);
void				ft_sort_env(t_minishell *mini);

/**************************     5_builtins    *******************************/
int					ft_cd(t_minishell *mini, char **current);
int					ft_echo(char **av);
int					ft_env(t_minishell *mini);
int					ft_exit(t_minishell *mini);
int					ft_export(t_minishell *mini, char **current);
int					ft_pwd(void);
int					ft_unset(t_minishell *mini, char **current);

/**************************       6_free       *******************************/
void				ft_free_list(t_token *list);
void				ft_free_tab(char **str);
void				ft_cleanup_cycle(t_minishell *mini);

#endif