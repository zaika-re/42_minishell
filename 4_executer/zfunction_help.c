#include "minishell.h"

void	clean_path(t_minishell *mini)
{
	ft_cleanup_cycle(mini);
	ft_free_tab(mini->envp);
	if (mini->pid)
		free(mini->pid);
	exit(mini->exit_status);
}

char	has_open_quote(char *str)
{
	int		i;
	char	open_quote;

	i = 0;
	open_quote = 0;
	while (str[i])
	{
		if (open_quote == 0 && str[i] == '\'')
			open_quote = str[i];
		else if ((open_quote == 0 && str[i] == '\"'))
			open_quote = str[i];
		else if (open_quote != 0 && str[i] == open_quote)
			open_quote = 0;
		i++;
	}
	return (open_quote);
}

char	*get_prompt_line(void)
{
	char	current[1024];
	char	*temp;
	char	*prompt;

	if (!isatty(STDIN_FILENO))
		return (ft_strdup(""));
	if (getcwd(current, sizeof(current)) == NULL)
		return (ft_strdup("minishell> "));
	temp = ft_strjoin(PURPLE, current);
	prompt = ft_strjoin(temp, GREEN " $> " RED);
	free(temp);
	return (prompt);
}
