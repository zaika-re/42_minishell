#include "minishell.h"

void	ft_free_tab(char **tab)
{
	int	i;

	if (!tab)
		return ;
	i = 0;
	while (tab[i])
	{
		free(tab[i]);
		i++;
	}
	free(tab);
}

void	free_redir(t_redir *redir)
{
	t_redir	*tmp;

	while (redir)
	{
		tmp = redir->next;
		if (redir->file)
			free(redir->file);
		free(redir);
		redir = tmp;
	}
}

void	free_ast(t_cmd *cmd)
{
	if (!cmd)
		return ;
	if (cmd->next)
		free_ast(cmd->next);
	if (cmd->argv)
		ft_free_tab(cmd->argv);
	if (cmd->redirs)
		free_redir(cmd->redirs);
	free(cmd);
}

int	ft_strcmp(const char *str1, const char *str2)
{
	size_t	i;

	i = 0;
	if (!str1 || !str2)
		return (1);
	while (str1[i] && str2[i] && str1[i] == str2[i])
		i++;
	return ((unsigned char)str1[i] - (unsigned char)str2[i]);
}

void	ft_cleanup_cycle(t_minishell *mini)
{
	if (mini->list)
	{
		ft_free_list(mini->list);
		mini->list = NULL;
	}
	if (mini->ast)
	{
		free_ast(mini->ast);
		mini->ast = NULL;
	}
	mini->i = 0;
}
