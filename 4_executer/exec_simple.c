#include "minishell.h"

static int	is_it_builtin(t_minishell *mini)
{
	int	builtins;

	builtins = 0;
	if (mini->ast->argv && mini->ast->argv[0])
		builtins = is_builtins(mini->ast->argv[0]);
	if (builtins || ((!mini->ast->argv || !mini->ast->argv[0])
			&& mini->ast->redirs))
	{
		mini->stdin_save = dup(STDIN_FILENO);
		mini->stdout_save = dup(STDOUT_FILENO);
		if (fd_preparation(mini->ast) == 0)
		{
			if (builtins)
				mini->exit_status = exec_builtin(mini, mini->ast);
		}
		else
			mini->exit_status = 1;
		dup2(mini->stdin_save, STDIN_FILENO);
		dup2(mini->stdout_save, STDOUT_FILENO);
		close(mini->stdin_save);
		close(mini->stdout_save);
		return (1);
	}
	return (0);
}

void	ft_exec_simple(t_minishell *mini)
{
	int	pid;

	if (is_it_builtin(mini))
		return ;
	mini->stdin_save = -1;
	mini->stdout_save = -1;
	signal(SIGINT, SIG_IGN);
	pid = fork();
	if (pid == -1)
	{
		perror("fork");
		return ;
	}
	if (pid == 0)
	{
		signal(SIGINT, SIG_DFL);
		signal(SIGQUIT, SIG_DFL);
		if (fd_preparation(mini->ast) == 1)
			exit(1);
		exec(mini->ast, mini);
	}
	waitsolo(pid, mini);
}

static void	path_check(t_minishell *mini, t_cmd *cmd, char **path)
{
	struct stat	path_stat;

	*path = get_path(mini, cmd->argv[0]);
	if (!*path)
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd->argv[0], 2);
		if (mini->exit_status == 127)
			ft_putstr_fd(": command not found\n", 2);
		else if (mini->exit_status == 126)
			ft_putstr_fd(": Permission denied\n", 2);
		clean_path(mini);
	}
	if (stat(*path, &path_stat) == 0 && S_ISDIR(path_stat.st_mode))
	{
		ft_putstr_fd("minishell: ", 2);
		ft_putstr_fd(cmd->argv[0], 2);
		ft_putstr_fd(": Is a directory\n", 2);
		free(*path);
		ft_cleanup_cycle(mini);
		ft_free_tab(mini->envp);
		if (mini->pid)
			free(mini->pid);
		exit(126);
	}
}

static void	exec2(t_cmd *cmd, t_minishell *mini)
{
	char	*path;

	if (ft_strchr(cmd->argv[0], '/'))
	{
		if (access(cmd->argv[0], F_OK) != 0)
		{
			ft_putstr_fd("minishell: ", 2);
			ft_putstr_fd(cmd->argv[0], 2);
			ft_putstr_fd(": No such file or directory\n", 2);
			exit(127);
		}
	}
	path_check(mini, cmd, &path);
	if (execve(path, cmd->argv, mini->envp) == -1)
	{
		perror("minishell");
		free(path);
		exit(126);
	}
}

void	exec(t_cmd *cmd, t_minishell *mini)
{
	mini->exit_status = 127;
	if (!cmd || !cmd->argv || !cmd->argv[0])
	{
		ft_cleanup_cycle(mini);
		if (mini->envp)
			ft_free_tab(mini->envp);
		if (mini->pid)
			free(mini->pid);
		exit(EXIT_SUCCESS);
	}
	if (cmd->argv[0][0] == '\0')
	{
		ft_putstr_fd("minishell: command not found\n", 2);
		ft_cleanup_cycle(mini);
		if (mini->envp)
			ft_free_tab(mini->envp);
		exit(127);
	}
	exec2(cmd, mini);
}
