#include "minishell.h"

static void	handle_pipe(t_minishell *mini, t_cmd *current)
{
	if (mini->fd_temp != -1)
	{
		if (dup2(mini->fd_temp, STDIN_FILENO) == -1)
			perror("minishell: dup2");
		close(mini->fd_temp);
	}
	if (current->next)
	{
		close(mini->fd_pipe[0]);
		if (dup2(mini->fd_pipe[1], STDOUT_FILENO) == -1)
			perror("minishel: dup2");
		close(mini->fd_pipe[1]);
	}
}

static int	child_fd(t_minishell *mini, t_cmd *current, t_cmd *head)
{
	if (fd_preparation(current) == 1)
	{
		ft_cleanup_cycle(mini);
		ft_free_tab(mini->envp);
		free(mini->pid);
		mini->ast = head;
		return (1);
	}
	return (0);
}

static void	child_business(t_minishell *mini, t_cmd *current, int code,
		t_cmd *head)
{
	handle_pipe(mini, current);
	if (child_fd(mini, current, head) == 1)
		exit(EXIT_FAILURE);
	if (!current || !current->argv)
	{
		ft_cleanup_cycle(mini);
		ft_free_tab(mini->envp);
		free(mini->pid);
		exit(0);
	}
	mini->ast = current;
	if (is_builtins(current->argv[0]))
	{
		code = exec_builtin(mini, current);
		mini->ast = head;
		ft_cleanup_cycle(mini);
		ft_free_tab(mini->envp);
		free(mini->pid);
		exit(code);
	}
	mini->ast = head;
	exec(current, mini);
}

static void	loop_business(t_minishell *mini, t_cmd *current, int code,
		t_cmd *head)
{
	int	i;

	i = 0;
	while (current)
	{
		ft_remove_empty_args(current->argv);
		if (current->next)
		{
			if (pipe(mini->fd_pipe) == -1)
				perror("Pipe");
		}
		mini->pid[i] = fork();
		if (mini->pid[i] == 0)
			child_business(mini, current, code, head);
		if (mini->fd_temp != -1)
			close(mini->fd_temp);
		if (current->next)
		{
			close(mini->fd_pipe[1]);
			mini->fd_temp = mini->fd_pipe[0];
		}
		current = current->next;
		i++;
	}
	waitpids(mini, i);
}

void	ft_loop(t_minishell *mini)
{
	t_cmd	*current;
	t_cmd	*head;
	int		nb_cmds;
	int		code;

	code = 0;
	nb_cmds = count_cmds(mini->ast);
	mini->pid = malloc(sizeof(pid_t) * nb_cmds);
	current = mini->ast;
	head = mini->ast;
	mini->fd_temp = -1;
	loop_business(mini, current, code, head);
	if (mini->fd_temp != -1)
		close(mini->fd_temp);
}
