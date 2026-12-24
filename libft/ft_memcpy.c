#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	unsigned char		*d;
	const unsigned char	*s;

	if (!dest && !src)
		return (NULL);
	if (dest == src)
		return (dest);
	d = (unsigned char *) dest;
	s = (const unsigned char *) src;
	while (n)
	{
		*(d++) = *(s++);
		n--;
	}
	return (dest);
}
