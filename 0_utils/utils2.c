#include "minishell.h"

void	ft_remove_empty_args(char **argv)
{
	int	i;
	int	j;

	i = 0;
	j = 0;
	if (!argv || !argv[i])
		return ;
	while (argv[i])
	{
		if (argv[i][0] != '\0' || (ft_strcmp(argv[0], "cd") == 0 && i == 1))
		{
			argv[j] = argv[i];
			j++;
		}
		else
			free(argv[i]);
		i++;
	}
	argv[j] = NULL;
}

int	ft_count_args(char **argv)
{
	int	i;

	i = 0;
	while (argv[i])
		i++;
	return (i);
}

int	count_cmds(t_cmd *cmd)
{
	int	i;

	i = 0;
	while (cmd)
	{
		i++;
		cmd = cmd->next;
	}
	return (i);
}
