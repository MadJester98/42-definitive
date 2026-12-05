/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memchr.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 16:32:15 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/26 16:32:16 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memchr(const void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*res;
	unsigned char	x;

	res = (unsigned char *)s;
	i = 0;
	x = c;
	while (i < n)
	{
		if (res[i] != x)
			i++;
		else
			return (&res[i]);
	}
	return (NULL);
}

/*int	main(void)
{
	int tab[7] = {-49, 49, 1, -1, 0, -2, 2};
	
	printf("%s", (char *)ft_memchr(tab, -1, 7));
	return (0);
}*/
