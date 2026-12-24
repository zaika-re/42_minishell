#include "minishell.h"

int	ft_env(t_minishell *mini)
{
	int	i;

	i = 0;
	if (!mini->envp)
		return (0);
	if (mini->ast->argv[1])
	{
		ft_putstr_fd("minishell: too many argument\n", 2);
		return (1);
	}
	while (mini->envp[i])
	{
		if (ft_strchr(mini->envp[i], '='))
		{
			ft_putstr_fd(mini->envp[i], 1);
			write(1, "\n", 1);
		}
		i++;
	}
	return (0);
}
