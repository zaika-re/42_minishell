#include "minishell.h"

char	*ft_append_str(char *base, char *append)
{
	char	*new_str;

	if (!base)
		return (ft_strdup(append));
	else if (!append)
		return (base);
	new_str = ft_strjoin(base, append);
	free(base);
	return (new_str);
}

char	*ft_append_char(char *base, char c)
{
	char	str[2];

	str[0] = c;
	str[1] = '\0';
	return (ft_append_str(base, str));
}

char	*ft_get_env(char **envp, char *key)
{
	int	i;
	int	len;

	i = 0;
	len = ft_strlen(key);
	while (envp[i])
	{
		if (ft_strncmp(envp[i], key, len) == 0 && envp[i][len] == '=')
			return (envp[i] + len + 1);
		i++;
	}
	return ("");
}
