#include "minishell.h"

void	waitpids(t_minishell *mini, int i)
{
	int	j;
	int	status;

	status = 0;
	j = 0;
	while (j < i)
	{
		waitpid(mini->pid[j], &status, 0);
		if (j == i - 1)
		{
			if (WIFEXITED(status))
				mini->exit_status = WEXITSTATUS(status);
			else if (WIFSIGNALED(status))
				mini->exit_status = 128 + WTERMSIG(status);
		}
		j++;
	}
	free(mini->pid);
	mini->pid = NULL;
}

void	waitsolo(int pid, t_minishell *mini)
{
	int	status;

	status = 0;
	waitpid(pid, &status, 0);
	if (WIFEXITED(status))
		mini->exit_status = WEXITSTATUS(status);
	else if (WIFSIGNALED(status))
	{
		mini->exit_status = 128 + WTERMSIG(status);
		if (WTERMSIG(status) == SIGINT)
			write(1, "\n", 1);
		else if (WTERMSIG(status) == SIGQUIT)
			ft_putstr_fd("Quit (core dump)\n", 1);
	}
	signal_setup();
}

int	waitheredoc(int pid, t_minishell *mini)
{
	int	status;

	status = 0;
	signal(SIGINT, SIG_IGN);
	waitpid(pid, &status, 0);
	signal_setup();
	if (WIFSIGNALED(status))
	{
		signal_setup();
		mini->exit_status = 128 + WTERMSIG(status);
		if (WTERMSIG(status) == SIGINT)
			write(1, "\n", 1);
		return (1);
	}
	if (WIFEXITED(status))
		mini->exit_status = WEXITSTATUS(status);
	return (0);
}
