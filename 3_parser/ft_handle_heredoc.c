#include "minishell.h"

static char	*loop_expander_var(char *str, int *i, char *new_str,
		t_minishell *mini)
{
	int		start;
	char	*key;
	char	*val;

	(*i)++;
	if (str[*i] == '?')
	{
		val = ft_itoa(mini->exit_status);
		new_str = ft_append_str(new_str, val);
		free(val);
		(*i)++;
	}
	else if (ft_isalpha(str[*i]) || str[*i] == '_')
	{
		start = *i;
		while (ft_isalnum(str[*i]) || str[*i] == '_')
			(*i)++;
		key = ft_substr(str, start, *i - start);
		val = ft_get_env(mini->envp, key);
		new_str = ft_append_str(new_str, val);
		free(key);
	}
	else
		new_str = ft_append_char(new_str, '$');
	return (new_str);
}

char	*ft_expand_var_in_str(char *str, t_minishell *mini)
{
	int		i;
	char	*new_str;

	i = 0;
	new_str = ft_strdup("");
	while (str[i])
	{
		if (str[i] == '$')
			new_str = loop_expander_var(str, &i, new_str, mini);
		else
		{
			new_str = ft_append_char(new_str, str[i]);
			i++;
		}
	}
	free(str);
	return (new_str);
}

static void	loop_handle_doc(t_minishell *mini, t_token *delimiter, int fd)
{
	char	*line;

	while (1)
	{
		line = readline("> ");
		if (line == NULL || ft_strcmp(line, delimiter->content) == 0)
		{
			if (line)
				free(line);
			else
				ft_printf_color(RED,
					"Warning: here-doc delimited by end-of-file (wanted `%s`)\n",
					delimiter->content);
			break ;
		}
		if (delimiter->expand_body && ft_strchr(line, '$'))
			line = ft_expand_var_in_str(line, mini);
		ft_putendl_fd(line, fd);
		free(line);
	}
}

static void	child_businessdoc(t_token *delimiter, t_redir *redir,
		t_minishell *mini, int fd)
{
	signal(SIGINT, SIG_DFL);
	loop_handle_doc(mini, delimiter, fd);
	close(fd);
	if (redir->file)
	{
		free(redir->file);
		redir->file = NULL;
	}
	ft_cleanup_cycle(mini);
	if (mini->envp)
		ft_free_tab(mini->envp);
	exit(0);
}

int	ft_handle_heredoc(t_token *delimiter, t_redir *redir, t_minishell *mini)
{
	pid_t	pid;
	int		fd;

	fd = open(".heredoc.tmp", O_CREAT | O_WRONLY | O_TRUNC, 0664);
	if (fd < 0)
		return (-1);
	redir->file = ft_strdup(".heredoc.tmp");
	pid = fork();
	if (pid == -1)
		return (ft_error("minishell: fork failed\n", 1, 2, mini), 1);
	if (pid == 0)
	{
		child_businessdoc(delimiter, redir, mini, fd);
	}
	close(fd);
	return (waitheredoc(pid, mini));
}
