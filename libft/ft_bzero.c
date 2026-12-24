#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	char	*p;

	p = (char *) s;
	while (n)
	{
		*(p++) = 0;
		n--;
	}
}
