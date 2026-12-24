#include "minishell.h"

static void	error_chdir(char *path)
{
	ft_putstr_fd("cd: ", 2);
	ft_putstr_fd(path, 2);
	ft_putstr_fd(": ", 2);
	ft_putstr_fd(strerror(errno), 2);
	ft_putstr_fd("\n", 2);
}

int	ft_cd(t_minishell *mini, char **current)
{
	char	*path;
	char	*old_path;
	char	*actually;

	old_path = getcwd(NULL, 0);
	if (ft_count_args(current) > 2)
	{
		write(2, "cd: too many arguments\n", 23);
		return (free(old_path), 1);
	}
	if (!current[1])
		path = ft_get_env2(mini, "HOME=");
	else
		path = current[1];
	if (!path)
	{
		write(2, "cd: HOME not set\n", 18);
		return (free(old_path), 1);
	}
	if (chdir(path) == -1)
		return (error_chdir(path), free(old_path), 1);
	actually = getcwd(NULL, 0);
	update_env_var(mini, "OLDPWD=", old_path);
	update_env_var(mini, "PWD=", actually);
	return (free(old_path), free(actually), 0);
}

char	*ft_get_env2(t_minishell *mini, char *key)
{
	int	i;

	i = 0;
	while (mini->envp && mini->envp[i] && ft_strncmp(mini->envp[i], key,
			ft_strlen(key)))
		i++;
	if (!mini->envp || !mini->envp[i])
		return (NULL);
	return (mini->envp[i] + ft_strlen(key));
}

int	update_env_var(t_minishell *mini, char *key, char *value)
{
	int		i;
	char	*new_var;

	i = 0;
	if (!value)
		return (1);
	while (mini->envp && mini->envp[i])
	{
		if (ft_strncmp(mini->envp[i], key, ft_strlen(key)) == 0)
		{
			new_var = ft_strjoin(key, value);
			if (!new_var)
				return (1);
			free(mini->envp[i]);
			mini->envp[i] = new_var;
			return (0);
		}
		i++;
	}
	return (1);
}
