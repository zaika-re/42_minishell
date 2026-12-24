#include "minishell.h"

void	ft_double_free(char **double_ptr)
{
	int	i;

	i = 0;
	if (!double_ptr)
		return ;
	while (double_ptr[i])
		free(double_ptr[i++]);
	free(double_ptr);
}

void	ft_free_list(t_token *list)
{
	t_token	*tmp;

	if (!list)
		return ;
	while (list)
	{
		free(list->content);
		tmp = list->next;
		free(list);
		list = tmp;
	}
}
