/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strmapi.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/04 18:56:23 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/12/04 18:56:25 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strmapi(char const *s, char (*f)(unsigned int, char))
{
	unsigned int	i;
	char			*ar;

	i = 0;
	ar = malloc((ft_strlen(s) + 1) * sizeof(char));
	if (!s || !f || !ar)
		return (NULL);
	while (s[i] != '\0')
	{
		ar[i] = f(i, s[i]);
		i++;
	}
	ar[i] = '\0';
	return (ar);
}

/*char	ft_tolower(unsigned int b, char c)
{
	b++;
	if (c > 64 && c < 91)
		c = c + 32;
	return (c);
}

int	main(void)
{
	char	*str = "BAAAA";
	char	*btr = ft_strmapi(str, ft_tolower);

	printf("%s\n", btr);
	free(btr);
	return 0;
}*/
