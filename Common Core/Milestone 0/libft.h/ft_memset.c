/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memset.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 16:19:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/26 16:19:32 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	*ft_memset(void *s, int c, size_t n)
{
	size_t			i;
	unsigned char	*res;
	unsigned char	x;

	i = 0;
	res = s;
	x = c;
	while (i < n)
	{
		*res = x;
		i++;
		res++;
	}
	res -= i + 1;
	return (s);
}

/*int	main(void)
{
	void	*ciao = "parola";
	
	ft_memset(ciao, 't', 3);
	printf("%p\n", ciao);
	return (0);
}*/
