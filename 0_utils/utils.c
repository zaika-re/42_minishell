#include "minishell.h"

void	ft_init(t_minishell *mini, char **envp)
{
	ft_memset(mini, 0, sizeof(t_minishell));
	mini->envp = ft_copy_env(envp);
}

void	ft_error_exit(char *str, int fd, int exit_status)
{
	ft_putstr_fd(str, fd);
	exit(exit_status);
}

void	ft_error(char *str, int fd, int exit_status, t_minishell *mini)
{
	mini->exit_status = exit_status;
	ft_putstr_fd(str, fd);
}

int	ft_is_redir(int type)
{
	return (type == HEREDOC || type == APPEND || type == REDIR_IN
		|| type == REDIR_OUT);
}
