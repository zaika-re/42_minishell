#include "libft.h"

char	*ft_strrchr(const char *s, int c)
{
	char			*occ;
	unsigned char	uc;

	occ = NULL;
	uc = (unsigned char) c;
	while (*s)
	{
		if ((unsigned char)*s == uc)
			occ = (char *) s;
		s++;
	}
	if ((unsigned char) *s == uc)
		return ((char *)s);
	return (occ);
}
