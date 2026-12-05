/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strdup.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/02 11:17:56 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/12/02 11:17:58 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strdup(const char *s)
{
	size_t	i;
	size_t	size;
	char	*dup;

	i = 0;
	size = ft_strlen(s);
	dup = malloc((size + 1) * sizeof(char));
	if (!dup)
		return (NULL);
	while (i < size && s[i] != '\0')
	{
		dup[i] = s[i];
		i++;
	}
	dup[i] = '\0';
	return (dup);
}

/*int	main(int argc, char **argv)
{
	if (argc == 2)
	{
		char	*word;
		word = ft_strdup(argv[1]);
		printf("%s\n", argv[1]);
		printf("%s\n", word);
		free(word);
	}
	return (0);
}*/
