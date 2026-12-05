/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strrchr.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 15:42:37 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/25 15:42:41 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strrchr(const char *str, int c)
{
	int	i;

	i = 0;
	while (str[i] != '\0')
		i++;
	while (i >= 0)
	{
		if (str[i] != c)
			i--;
		else
			return ((char *)(&str[i]));
	}
	return (NULL);
}

/*int	main(void)
{
	char	word[] = "Hello World";
	char	c = 'o';
	
	printf("ft =%s\n", ft_strrchr(word, c));
	printf("real =%s\n", strrchr(word, c));
	return (0);
}*/
