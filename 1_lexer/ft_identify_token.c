#include "minishell.h"
#include <stdio.h>

int	ft_is_space(char c)
{
	if ((c >= 9 && c <= 13) || c == 32)
		return (1);
	return (0);
}

void	ft_add_token(t_type type, char *symbol, t_minishell *mini)
{
	t_token	*token;

	token = malloc(sizeof(t_token));
	if (!token)
		ft_error_exit("ft_add_token: malloc allocation failed for `token`.\n",
			2, 2);
	token->type = type;
	token->content = symbol;
	token->next = NULL;
	ft_lst_token_add_back(token, mini);
}

int	ft_is_op(char *line, t_minishell *mini)
{
	if (line[0] == '|')
		return (mini->i++, ft_add_token(PIPE, ft_strdup("|"), mini), 1);
	else if (line[0] == '<' && line[1] == '<')
		return (mini->i += 2, ft_add_token(HEREDOC, ft_strdup("<<"), mini), 2);
	else if (line[0] == '>' && line[1] == '>')
		return (mini->i += 2, ft_add_token(APPEND, ft_strdup(">>"), mini), 2);
	else if (line[0] == '<')
		return (mini->i++, ft_add_token(REDIR_IN, ft_strdup("<"), mini), 1);
	else if (line[0] == '>')
		return (mini->i++, ft_add_token(REDIR_OUT, ft_strdup(">"), mini), 1);
	return (0);
}
