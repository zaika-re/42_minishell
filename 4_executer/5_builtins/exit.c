#include "minishell.h"

static int	is_numerik(char *str)
{
	int	i;

	i = 0;
	if (!str[i])
		return (0);
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (!str[i])
		return (0);
	while (str[i])
	{
		if (!ft_isdigit(str[i]))
			return (0);
		i++;
	}
	return (1);
}

static void	error_exit(t_minishell *mini)
{
	ft_putstr_fd("exit: ", 2);
	ft_putstr_fd(mini->ast->argv[1], 2);
	ft_putstr_fd(": numeric argument required\n", 2);
}

static void	clean_exit(t_minishell *mini)
{
	if (mini->envp)
		ft_free_tab(mini->envp);
	if (mini->stdin_save != -1)
		close(mini->stdin_save);
	if (mini->stdout_save != -1)
		close(mini->stdout_save);
	rl_clear_history();
	ft_cleanup_cycle(mini);
}

int	ft_exit(t_minishell *mini)
{
	long long	code;

	if (isatty(STDIN_FILENO))
		ft_putstr_fd("exit\n", 1);
	if (!mini->ast || !mini->ast->argv || !mini->ast->argv[1])
	{
		clean_exit(mini);
		exit(mini->exit_status);
	}
	if (!is_numerik(mini->ast->argv[1]))
	{
		error_exit(mini);
		clean_exit(mini);
		exit(2);
	}
	if (mini->ast->argv[2])
	{
		ft_putstr_fd("exit: too many arguments\n", 2);
		mini->exit_status = 1;
		return (1);
	}
	code = ft_atoi(mini->ast->argv[1]);
	clean_exit(mini);
	exit(code % 256);
}
