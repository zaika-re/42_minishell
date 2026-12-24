#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	unsigned char	*p;
	unsigned char	new_val;

	p = (unsigned char *) s;
	new_val = (unsigned char) c;
	while (n--)
		*(p++) = new_val;
	return (s);
}
