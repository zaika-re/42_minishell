#include "minishell.h"
#include <stdio.h>

void	ft_lexer(t_minishell *mini)
{
	mini->i = 0;
	while (mini->line[mini->i])
	{
		while (mini->line[mini->i] && ft_is_space(mini->line[mini->i]))
			mini->i++;
		if (mini->line[mini->i] && !ft_is_op(mini->line + mini->i, mini))
			ft_add_token(WORD, ft_extract_word(mini), mini);
	}
}
