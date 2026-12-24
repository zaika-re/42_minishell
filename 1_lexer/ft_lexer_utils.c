#include "minishell.h"

char	*ft_extract_word(t_minishell *mini)
{
	char	*word;
	int		len;

	len = 0;
	mini->quote = 0;
	while (mini->line[mini->i] && ft_is_space(mini->line[mini->i]))
		mini->i++;
	while (mini->line[mini->i])
	{
		if ((mini->line[mini->i] == '\'' || mini->line[mini->i] == '\"')
			&& mini->quote == 0)
			mini->quote = mini->line[mini->i];
		else if (mini->line[mini->i] == mini->quote)
			mini->quote = 0;
		if (mini->quote == 0 && (ft_strchr("<>|", mini->line[mini->i])
				|| ft_is_space(mini->line[mini->i])))
			break ;
		len++;
		(mini->i)++;
	}
	word = malloc(sizeof(char) * (len + 1));
	if (!word)
		ft_error_exit("ft_extract_word: malloc allocation failed.\n", 2, 2);
	ft_strlcpy(word, mini->line + mini->i - len, len + 1);
	return (word);
}

t_token	*ft_lst_token_last(t_token *list)
{
	t_token	*tmp;

	if (!list)
		return (NULL);
	tmp = list;
	while (tmp->next)
		tmp = tmp->next;
	return (tmp);
}

void	ft_lst_token_add_back(t_token *token, t_minishell *mini)
{
	t_token	*last;

	last = ft_lst_token_last(mini->list);
	if (!last)
		mini->list = token;
	else
		last->next = token;
}
