#include "minishell.h"

static void	loop_search2(t_minishell *mini, char **new_env, char *key)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	while (mini->envp[i])
	{
		if (ft_strncmp(key, mini->envp[i], ft_strlen(key)) == 0
			&& (mini->envp[i][ft_strlen(key)] == '='
			|| mini->envp[i][ft_strlen(key)] == '\0'))
			free(mini->envp[i]);
		else
		{
			new_env[j] = mini->envp[i];
			j++;
		}
		i++;
	}
	new_env[j] = NULL;
	free(mini->envp);
	mini->envp = new_env;
}

int	remove_env_var(t_minishell *mini, char *key)
{
	int		i;
	char	**new_env;

	i = 0;
	while (mini->envp[i])
		i++;
	new_env = malloc(sizeof(char *) * (i + 1));
	if (!new_env)
		return (1);
	loop_search2(mini, new_env, key);
	return (0);
}

static void	error_unset(char **current, int *i)
{
	ft_putstr_fd("minishell: unset '", 2);
	ft_putstr_fd(current[*i], 2);
	ft_putstr_fd("': not a valid identifier\n", 2);
}

int	ft_unset(t_minishell *mini, char **current)
{
	int	i;
	int	retour;

	i = 1;
	retour = 0;
	if (!current[1])
		return (0);
	while (current[i])
	{
		if (!valid_env(current[i]) || ft_strchr(current[i], '='))
		{
			error_unset(current, &i);
			retour = 1;
		}
		else
			remove_env_var(mini, current[i]);
		i++;
	}
	return (retour);
}
