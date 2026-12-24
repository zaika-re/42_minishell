#include "minishell.h"

static int	fd_preparation_solo(t_redir *cur_red, int *fd)
{
	if (cur_red->type == REDIR_IN)
	{
		*fd = open(cur_red->file, O_RDONLY);
		if (*fd == -1)
			return (perror(cur_red->file), 1);
		if (dup2(*fd, STDIN_FILENO) == -1)
			return (perror("dup2"), close(*fd), 1);
	}
	else if (cur_red->type == REDIR_OUT)
	{
		*fd = open(cur_red->file, O_TRUNC | O_WRONLY | O_CREAT, 0644);
		if (*fd == -1)
			return (perror(cur_red->file), 1);
		if (dup2(*fd, STDOUT_FILENO) == -1)
			return (perror("dup2"), close(*fd), 1);
	}
	return (0);
}

static int	fd_preparation_dooble(t_redir *cur_red, int *fd)
{
	if (cur_red->type == HEREDOC)
	{
		*fd = open(cur_red->file, O_RDONLY);
		if (*fd == -1)
			return (perror(cur_red->file), 1);
		if (dup2(*fd, STDIN_FILENO) == -1)
			return (perror("dup2"), close(*fd), 1);
	}
	else if (cur_red->type == APPEND)
	{
		*fd = open(cur_red->file, O_APPEND | O_WRONLY | O_CREAT, 0644);
		if (*fd == -1)
			return (perror(cur_red->file), 1);
		if (dup2(*fd, STDOUT_FILENO) == -1)
			return (perror("dup2"), close(*fd), 1);
	}
	return (0);
}

int	fd_preparation(t_cmd *cmd)
{
	t_redir	*cur_red;
	int		fd;

	cur_red = cmd->redirs;
	while (cur_red)
	{
		fd = -1;
		if (fd_preparation_solo(cur_red, &fd))
			return (1);
		else if (fd_preparation_dooble(cur_red, &fd))
			return (1);
		if (fd != -1)
			close(fd);
		cur_red = cur_red->next;
	}
	return (0);
}
