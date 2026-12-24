#include "minishell.h"

char	*get_path_loop(t_minishell *mini, char **all_path, char *full_path,
	char *cmd)
{
	char	*path;
	int		i;

	path = NULL;
	i = 0;
	while (all_path[i])
	{
		path = ft_strjoin(all_path[i], "/");
		full_path = ft_strjoin(path, cmd);
		free(path);
		if (access(full_path, F_OK) == 0)
		{
			mini->exit_status = 126;
			if (access(full_path, X_OK) == 0)
				return (ft_free_tab(all_path), full_path);
		}
		free(full_path);
		i++;
	}
	ft_free_tab(all_path);
	return (NULL);
}

char	*get_path(t_minishell *mini, char *cmd)
{
	char	**all_path;
	char	*full_path;

	full_path = NULL;
	if (!cmd || !cmd[0])
		return (NULL);
	if (is_path(cmd))
	{
		full_path = ft_strdup(cmd);
		if (access(full_path, F_OK) == 0)
		{
			mini->exit_status = 126;
			if (access(full_path, X_OK) == 0)
				return (full_path);
		}
		free(full_path);
		return (NULL);
	}
	all_path = ft_path(mini);
	if (!all_path)
		return (NULL);
	return (get_path_loop(mini, all_path, full_path, cmd));
}

int	is_path(char *str)
{
	int	i;

	i = 0;
	while (str[i])
	{
		if (str[i] == '/')
			return (1);
		i++;
	}
	return (0);
}

char	**ft_path(t_minishell *mini)
{
	int	i;

	i = 0;
	if (!mini->envp)
		return (NULL);
	while (mini->envp[i] && mini->envp && ft_strncmp(mini->envp[i], "PATH=", 5))
		i++;
	if (!mini->envp || !mini->envp[i])
		return (NULL);
	return (ft_split(mini->envp[i] + 5, ':'));
}
