#include "minishell.h"

static int	echo_loop(char **av, int i, int n_flag)
{
	while (av[i])
	{
		ft_putstr_fd(av[i], 1);
		i++;
		if (av[i])
			ft_putchar_fd(' ', 1);
	}
	if (n_flag == 0)
		ft_putchar_fd('\n', 1);
	return (0);
}

int	ft_echo(char **av)
{
	int	i;
	int	j;
	int	n_flag;

	i = 1;
	n_flag = 0;
	while (av[i] && av[i][0] == '-' && av[i][1] == 'n')
	{
		j = 1;
		while (av[i][j])
		{
			if (av[i][j] != 'n')
				break ;
			j++;
		}
		if (!av[i][j])
		{
			i++;
			n_flag = 1;
		}
		else
			break ;
	}
	return (echo_loop(av, i, n_flag));
}
