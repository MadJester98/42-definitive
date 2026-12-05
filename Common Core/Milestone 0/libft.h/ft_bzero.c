/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_bzero.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/26 16:14:50 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/26 16:14:53 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

void	ft_bzero(void *s, size_t n)
{
	size_t			i;
	unsigned char	*res;

	res = (unsigned char *)s;
	i = 0;
	while (i < n)
	{
		res[i] = '\0';
		i++;
	}
}

/*int	main(void)
{
	char	ciao[] = "parola";
	
	ft_bzero(ciao + 2, 2);
	printf("%s\n", ciao);
	return (0);
}*/
