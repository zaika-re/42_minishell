#include "minishell.h"

t_cmd	*ft_create_command(t_minishell *mini)
{
	t_cmd	*cmd;
	t_cmd	*last;

	last = NULL;
	cmd = ft_calloc(1, sizeof(t_cmd));
	if (!cmd)
		ft_error_exit("ft_create_command: malloc allocation failed for `cmd`.\n",
			2, 2);
	last = mini->ast;
	if (!last)
		mini->ast = cmd;
	else
	{
		while (last->next)
			last = last->next;
		last->next = cmd;
	}
	cmd->next = NULL;
	return (cmd);
}

int	check_syntax_pipes(t_minishell *mini)
{
	t_token	*cur;

	cur = mini->list;
	if (cur && cur->type == PIPE)
	{
		ft_putstr_fd("minishell: syntax error near unexpected token `|'\n", 2);
		mini->exit_status = 2;
		return (1);
	}
	while (cur)
	{
		if (cur->type == PIPE)
		{
			if (!cur->next || cur->next->type == PIPE)
			{
				ft_putstr_fd("minis: syntax error near unexpected token `|'\n",
					2);
				mini->exit_status = 2;
				return (1);
			}
		}
		cur = cur->next;
	}
	return (0);
}

int	ft_handle_redirs(t_token *token, t_cmd *cmd, t_minishell *mini)
{
	t_redir	*last;
	t_redir	*redir;

	if (!token->next || token->next->type != WORD)
	{
		return (ft_error("minis: syntax error near unexpected token `newline'\n",
				2, 2, mini), 1);
	}
	redir = ft_calloc(1, sizeof(t_redir));
	if (!redir)
		ft_error_exit("malloc allocation failed\n", 2, 2);
	redir->type = token->type;
	redir->next = NULL;
	last = cmd->redirs;
	if (!last)
		cmd->redirs = redir;
	else
	{
		while (last->next)
			last = last->next;
		last->next = redir;
	}
	if (redir_heredoc(mini, cmd, token, redir) == 1)
		return (1);
	return (0);
}

static int	check_parse(t_token **token, t_minishell *mini, t_cmd **current)
{
	if ((*token)->type != PIPE && !ft_is_redir((*token)->type)
		&& (*current)->argv == NULL)
		ft_fill_cmd_args((*current), (*token));
	else if ((*token)->type == PIPE)
		(*current) = NULL;
	else if (ft_is_redir((*token)->type))
	{
		if (ft_handle_redirs((*token), (*current), mini) != 0)
			return (1);
		if ((*token)->next)
			(*token) = (*token)->next;
	}
	return (0);
}

int	ft_parser(t_minishell *mini)
{
	t_token	*token;
	t_cmd	*current;

	token = mini->list;
	current = NULL;
	mini->ast = NULL;
	if (check_syntax_pipes(mini))
		return (ft_cleanup_cycle(mini), 1);
	while (token)
	{
		parse_create_cmd(mini, &current, token);
		if (check_parse(&token, mini, &current))
		{
			ft_cleanup_cycle(mini);
			return (1);
		}
		token = token->next;
	}
	return (0);
}
