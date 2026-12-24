#include "minishell.h"

int	valid_env(char *str)
{
	int	i;

	i = 0;
	if (!ft_isalpha(str[0]) && str[0] != '_')
		return (0);
	while (str[i] && str[i] != '=')
	{
		if (!ft_isalnum(str[i]) && str[i] != '_')
			return (0);
		i++;
	}
	return (1);
}

static int	loop_search(t_minishell *mini, int *i, int len, char *new_str)
{
	while (mini->envp[*i])
	{
		if (ft_strncmp(new_str, mini->envp[*i], len) == 0
			&& (mini->envp[*i][len] == '=' || mini->envp[*i][len] == '\0'))
		{
			if (!ft_strchr(new_str, '='))
				return (1);
			free(mini->envp[*i]);
			mini->envp[*i] = ft_strdup(new_str);
			return (1);
		}
		(*i)++;
	}
	return (0);
}

int	add_env_var(t_minishell *mini, char *new_str)
{
	int		i;
	int		len;
	char	**new_env;

	i = 0;
	len = 0;
	while (new_str[len] && new_str[len] != '=')
		len++;
	if (loop_search(mini, &i, len, new_str) == 1)
		return (0);
	new_env = malloc(sizeof(char *) * (i + 2));
	if (!new_env)
		return (1);
	i = -1;
	while (mini->envp[++i])
		new_env[i] = mini->envp[i];
	new_env[i] = ft_strdup(new_str);
	new_env[i + 1] = NULL;
	free(mini->envp);
	mini->envp = new_env;
	return (0);
}

int	ft_export(t_minishell *mini, char **current)
{
	int	i;
	int	retour;

	retour = 0;
	if (!current || !current[1])
		return (ft_sort_env(mini), 0);
	i = 1;
	while (current[i])
	{
		if (!valid_env(current[i]))
		{
			ft_putstr_fd("minishell: export '", 2);
			ft_putstr_fd(current[i], 2);
			ft_putstr_fd("': not a valid identifier\n", 2);
			retour = 1;
		}
		else
		{
			if (add_env_var(mini, current[i]) == 1)
				return (1);
		}
		i++;
	}
	return (retour);
}
