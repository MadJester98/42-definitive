/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcpy.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/12/06 15:49:16 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/12/06 15:49:17 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memcpy(void *dest, const void *src, size_t n)
{
	size_t			i;
	unsigned char	*d;
	unsigned char	*s;

	i = 0;
	d = (unsigned char *)dest;
	s = (unsigned char *)src;
	while (i < n && &s[i] != (void *)0)
	{
		d[i] = s[i];
		i++;
	}
	while (i++ < n)
		d[i] = '\0';
	return (d);
}

/*int	main(void)
{
	char	src[] = "ciao";
	char	dest[] = "arrivederci";
	unsigned int	n = 4;
	
	printf("%s\n", dest);
	ft_memcpy(dest, src, n);
	printf("%s\n", dest);
}*/
