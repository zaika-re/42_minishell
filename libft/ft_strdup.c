#include "libft.h"

char	*ft_strdup(const char *s)
{
	char	*copy;
	int		s_size;

	s_size = ft_strlen(s) + 1;
	copy = malloc(sizeof(char) * s_size);
	if (!copy)
		return (NULL);
	ft_strlcpy(copy, s, s_size);
	return (copy);
}
