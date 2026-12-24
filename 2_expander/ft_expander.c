#include "minishell.h"

void	ft_expander(t_minishell *mini)
{
	t_token	*tmp;

	tmp = mini->list;
	while (tmp)
	{
		if (tmp->type == HEREDOC && tmp->next)
		{
			if (ft_strchr(tmp->next->content, '"')
				|| ft_strchr(tmp->next->content, '\''))
				tmp->next->expand_body = 0;
			else
				tmp->next->expand_body = 1;
			ft_cleanup_quotes(tmp->next);
			tmp = tmp->next;
		}
		else if (tmp->type == WORD)
		{
			if (ft_strchr(tmp->content, '$'))
				ft_expand_var_in_token(tmp, mini);
			ft_cleanup_quotes(tmp);
		}
		tmp = tmp->next;
	}
}
