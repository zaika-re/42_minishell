#include "minishell.h"

int	ft_env_len(char **envp)
{
	int	i;

	i = 0;
	while (envp && envp[i])
		i++;
	return (i);
}

char	**ft_copy_env(char **envp)
{
	int		i;
	char	**new_env;

	i = 0;
	if (!envp)
		return (NULL);
	new_env = malloc(sizeof(char *) * (ft_env_len(envp) + 1));
	while (envp[i])
	{
		new_env[i] = ft_strdup(envp[i]);
		if (!new_env)
		{
			while (i > 0)
				free(new_env[--i]);
			free(new_env);
		}
		i++;
	}
	new_env[i] = NULL;
	return (new_env);
}
