/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_memcmp.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/27 11:57:42 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/27 11:57:43 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

int	ft_memcmp(const void *s1, const void *s2, size_t n)
{
	size_t			i;
	unsigned char	*temp1;
	unsigned char	*temp2;

	i = 0;
	temp1 = (unsigned char *)s1;
	temp2 = (unsigned char *)s2;
	if (n == 0)
		return (0);
	while (temp1[i] == temp2[i] && temp1[i] != '\0'
		&& temp2[i] != '\0' && i < (n - 1))
	{
		i++;
	}
	return (temp1[i] - temp2[i]);
}
/*
int	main(void)
{
	//char	st1[] = "ABA";
	//char	st2[] = "ABZ";

	printf("%d\n", ft_memcmp("t\200", "t\0", 2));
	printf("%d\n", memcmp("t\200", "t\0", 2));
	return (0);
}*/
