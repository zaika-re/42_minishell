#include "minishell.h"

static char	*handle_dollar_quotes(char *cont, char *str, int *i)
{
	if (cont[*i + 1] == '\'')
	{
		str = ft_append_char(str, '\'');
		*i += 2;
		while (cont[*i] && cont[*i] != '\'')
		{
			str = ft_append_char(str, cont[*i]);
			(*i)++;
		}
		if (cont[*i] == '\'')
		{
			str = ft_append_char(str, cont[*i]);
			(*i)++;
		}
	}
	else if (cont[*i + 1] == '\"')
	{
		str = ft_append_char(str, '\"');
		*i += 2;
	}
	return (str);
}

static char	*expand_env_var(char *content, t_minishell *mini, char *str, int *i)
{
	int		start;
	char	*key;
	char	*val;

	start = *i;
	while (ft_isalnum(content[*i]) || content[*i] == '_')
		(*i)++;
	key = ft_substr(content, start, *i - start);
	val = ft_get_env(mini->envp, key);
	str = ft_append_str(str, val);
	free(key);
	return (str);
}

static char	*expander_helper(t_token *token, t_minishell *mini, char *str,
		int *i)
{
	char	*val;

	(*i)++;
	if (token->content[*i] == '\0')
		return (ft_append_char(str, '$'));
	if (token->content[*i] == '?')
	{
		val = ft_itoa(mini->exit_status);
		str = ft_append_str(str, val);
		free(val);
		(*i)++;
	}
	else if (ft_isdigit(token->content[*i]))
		(*i)++;
	else if (ft_isalpha(token->content[*i]) || token->content[*i] == '_')
		str = expand_env_var(token->content, mini, str, i);
	else
		str = ft_append_char(str, '$');
	return (str);
}

void	ft_expand_var_in_token(t_token *token, t_minishell *mini)
{
	int		i;
	char	*str;
	bool	in_sq;

	i = 0;
	in_sq = 0;
	str = ft_strdup("");
	while (token->content[i])
	{
		if (token->content[i] == '$' && (token->content[i + 1] == '\''
				|| token->content[i + 1] == '\"'))
			str = handle_dollar_quotes(token->content, str, &i);
		else if (token->content[i] == '\'')
		{
			in_sq = !in_sq;
			str = ft_append_char(str, token->content[i]);
			i++;
		}
		else if (token->content[i] == '$' && !in_sq)
			str = expander_helper(token, mini, str, &i);
		else
			str = ft_append_char(str, token->content[i++]);
	}
	free(token->content);
	token->content = str;
}
