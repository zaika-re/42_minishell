#include "minishell.h"

int	exec_builtin(t_minishell *mini, t_cmd *current)
{
	if (!current->argv || !current->argv)
		return (-1);
	if (ft_strcmp(current->argv[0], "env") == 0)
		return (ft_env(mini));
	if (ft_strcmp(current->argv[0], "pwd") == 0)
		return (ft_pwd());
	if (ft_strcmp(current->argv[0], "echo") == 0)
		return (ft_echo(current->argv));
	if (ft_strcmp(current->argv[0], "export") == 0)
		return (ft_export(mini, current->argv));
	if (ft_strcmp(current->argv[0], "unset") == 0)
		return (ft_unset(mini, current->argv));
	if (ft_strcmp(current->argv[0], "exit") == 0)
		return (ft_exit(mini));
	if (ft_strcmp(current->argv[0], "cd") == 0)
		return (ft_cd(mini, current->argv));
	return (-1);
}

int	is_builtins(char *str)
{
	if (!str)
		return (0);
	if (ft_strcmp(str, "cd") == 0)
		return (1);
	if (ft_strcmp(str, "echo") == 0)
		return (1);
	if (ft_strcmp(str, "pwd") == 0)
		return (1);
	if (ft_strcmp(str, "export") == 0)
		return (1);
	if (ft_strcmp(str, "unset") == 0)
		return (1);
	if (ft_strcmp(str, "env") == 0)
		return (1);
	if (ft_strcmp(str, "exit") == 0)
		return (1);
	return (0);
}
