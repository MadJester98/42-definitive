/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_substr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 10:48:51 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/12/02 10:48:52 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_substr(char const *s, unsigned int start, size_t len)
{
	char		*str;
	size_t		i;
	int			j;

	if ((size_t)start >= ft_strlen(s))
	{
		str = malloc(1);
		if (!str)
			return (NULL);
		str[0] = '\0';
		return (str);
	}
	if (len > (ft_strlen(s) - (size_t)start))
		len = (ft_strlen(s) - (size_t)start);
	str = malloc((len + 1) * sizeof(char));
	if (!s)
		return (NULL);
	i = 0;
	j = start;
	while (i < len && s[j] != '\0')
		str[i++] = s[j++];
	str[i] = '\0';
	return (str);
}

/*int	main(void)
{
	char	*word = "montacarichi";
	unsigned int	starts = 5;
	size_t	leng = 10;
	char	*word2 = ft_substr(word, starts, leng);

	printf("%s\n", word2);
	free(word2);
	return (0);
}*/
