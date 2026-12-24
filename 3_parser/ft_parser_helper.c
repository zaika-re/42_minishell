#include "minishell.h"

int	redir_heredoc(t_minishell *mini, t_cmd *cmd, t_token *token,
		t_redir *redir)
{
	if (token->next)
	{
		if (token->type == HEREDOC)
		{
			if (ft_handle_heredoc(token->next, redir, mini) == 1)
			{
				cmd->redirs = redir;
				return (ft_cleanup_cycle(mini), 1);
			}
		}
		else
			redir->file = ft_strdup(token->next->content);
	}
	return (0);
}

int	parse_create_cmd(t_minishell *mini, t_cmd **current, t_token *token)
{
	if (!*current)
		*current = ft_create_command(mini);
	if (!*current && token->type == PIPE)
		return (ft_error("minishell: syntax error near unexpected token `|'\n",
				1, 2, mini), 1);
	return (0);
}

int	ft_count_args_token(t_token *token)
{
	int		count;
	t_token	*tmp;

	count = 0;
	tmp = token;
	while (tmp && tmp->type != PIPE)
	{
		if (ft_is_redir(tmp->type))
		{
			if (tmp->next && tmp->next->next)
			{
				tmp = tmp->next->next;
				continue ;
			}
			else
				break ;
		}
		else
			count++;
		tmp = tmp->next;
	}
	return (count);
}

void	ft_fill_cmd_args(t_cmd *cmd, t_token *token)
{
	int		i;
	t_token	*tmp;

	cmd->argv = malloc(sizeof(char *) * (ft_count_args_token(token) + 1));
	if (!cmd->argv)
		ft_error_exit("ft_fill_cmd_args: malloc failed for `argv`\n", 2, 2);
	tmp = token;
	i = 0;
	while (tmp && tmp->type != PIPE)
	{
		if (ft_is_redir(tmp->type))
		{
			if (tmp->next && tmp->next->next)
			{
				tmp = tmp->next->next;
				continue ;
			}
			else
				break ;
		}
		else
			cmd->argv[i++] = ft_strdup(tmp->content);
		tmp = tmp->next;
	}
	cmd->argv[i] = NULL;
}
