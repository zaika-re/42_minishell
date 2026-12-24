#include "minishell.h"

void	ft_sort_tab(char **tab, int a, int b)
{
	char	*tmp;

	tmp = tab[a];
	tab[a] = tab[b];
	tab[b] = tmp;
}

void	ft_bubblegum(t_minishell *mini, char **tab)
{
	int	i;
	int	j;
	int	env_len;

	i = 0;
	j = 0;
	env_len = ft_env_len(mini->envp);
	while (i < env_len)
	{
		j = 0;
		while (j < env_len - i - 1)
		{
			if (ft_strcmp(tab[j], tab[j + 1]) > 0)
				ft_sort_tab(tab, j, j + 1);
			j++;
		}
		i++;
	}
}

void	ft_print_substr(char *str)
{
	int		index;
	int		i;
	char	*substr;

	index = 0;
	while (str[index] && str[index] != '=')
		index++;
	if (!str[index])
		return ;
	index++;
	i = 0;
	while (str[i])
		i++;
	substr = ft_substr(str, index, i - index);
	if (!substr)
		ft_putstr_fd("malloc allocation failed.\n", 2);
	printf("\"%s\"\n", substr);
	free(substr);
}

void	ft_sort_env(t_minishell *mini)
{
	char	**copy;
	char	*substr;
	int		i;
	int		j;

	i = 0;
	copy = ft_copy_env(mini->envp);
	ft_bubblegum(mini, copy);
	while (copy[i])
	{
		j = 0;
		while (copy[i][j] != '=')
			j++;
		substr = ft_substr(copy[i], 0, j);
		printf("export %s=", substr);
		free(substr);
		ft_print_substr(copy[i]);
		i++;
	}
	ft_free_tab(copy);
}
