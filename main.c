#include "minishell.h"

char	*get_complete_line(void)
{
	char	*line;
	char	*next_line;
	char	*tmp;
	char	*prompt;

	prompt = get_prompt_line();
	line = readline(prompt);
	free(prompt);
	if (!line)
		return (NULL);
	while (has_open_quote(line))
	{
		if (has_open_quote(line) == '\'')
			next_line = readline("quote> ");
		else if (has_open_quote(line) == '\"')
			next_line = readline("dquote> ");
		if (!next_line)
			return (line);
		tmp = ft_strjoin(line, "\n");
		free(line);
		line = ft_strjoin(tmp, next_line);
		free(tmp);
		free(next_line);
	}
	return (line);
}

int	ft_process_input(t_minishell *mini)
{
	ft_lexer(mini);
	ft_expander(mini);
	if (ft_parser(mini) == 1)
		return (1);
	if (!mini->ast)
		return (1);
	if (mini->ast->next == NULL)
	{
		if (mini->ast->argv)
			ft_remove_empty_args(mini->ast->argv);
		ft_exec_simple(mini);
	}
	else
		ft_loop(mini);
	return (0);
}

static void	main_loop(t_minishell *mini)
{
	while (1)
	{
		mini->line = get_complete_line();
		if (!mini->line)
			break ;
		if (mini->line[0] != '\0')
		{
			add_history(mini->line);
			if (ft_process_input(mini) == 1)
			{
				ft_cleanup_cycle(mini);
				unlink(".heredoc.tmp");
				free(mini->line);
				continue ;
			}
			ft_cleanup_cycle(mini);
			unlink(".heredoc.tmp");
		}
		free(mini->line);
	}
}

int	main(int ac, char **av, char **envp)
{
	t_minishell	mini;

	(void)ac;
	(void)av;
	ft_memset(&mini, 0, sizeof(t_minishell));
	mini.envp = ft_copy_env(envp);
	mini.stdin_save = -1;
	mini.stdout_save = -1;
	mini.fd_temp = -1;
	signal_setup();
	main_loop(&mini);
	ft_exit(&mini);
	return (0);
}
