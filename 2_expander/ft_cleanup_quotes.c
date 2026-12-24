#include "minishell.h"

static int	ft_len_without_quotes(char *str)
{
	int		i;
	int		len;
	char	quote;

	i = 0;
	len = 0;
	quote = 0;
	while (str[i])
	{
		if ((str[i] == '\'' || str[i] == '\"') && quote == 0)
			quote = str[i];
		else if ((str[i] == '\'' || str[i] == '\"') && quote == str[i])
			quote = 0;
		else
			len++;
		i++;
	}
	return (len);
}

void	ft_copy_without_quotes(char *src, char *str)
{
	int		i;
	int		j;
	char	quote;

	i = 0;
	j = 0;
	quote = 0;
	while (src[i])
	{
		if ((src[i] == '\'' || src[i] == '\"') && quote == 0)
			quote = src[i];
		else if ((src[i] == '\'' || src[i] == '\"') && quote == src[i])
			quote = 0;
		else
			str[j++] = src[i];
		i++;
	}
	str[j] = '\0';
}

char	*ft_strip_quotes(char *str)
{
	char	*new_str;

	if (!str)
		return (NULL);
	new_str = malloc(sizeof(char) * (ft_len_without_quotes(str) + 1));
	if (!new_str)
		ft_error_exit("malloc failed.\n", 2, 2);
	ft_copy_without_quotes(str, new_str);
	return (new_str);
}

void	ft_cleanup_quotes(t_token *token)
{
	char	*tmp;

	tmp = ft_strip_quotes(token->content);
	free(token->content);
	token->content = tmp;
}
