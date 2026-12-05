/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_strchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/25 12:24:23 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/25 12:24:25 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

char	*ft_strchr(const char *str, int c)
{
	int		i;

	i = 0;
	while (str[i] != '\0')
	{
		if (str[i] != (char)(c))
			i++;
		else
			return ((char *)(&str[i]));
	}
	if (c == '\0')
		return ((char *)(&str[i]));
	return (NULL);
}

/*int	main(void)
{
	char	word[] = "";
	char	c = '\0';
	
	printf("ft =%s\n", ft_strchr(word, c));
	printf("real =%s\n", strchr(word, c));
	return (0);
}*/
