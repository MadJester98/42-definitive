/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_itoa.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 15:31:46 by aldel-lu          #+#    #+#             */
/*   Updated: 2025/11/29 15:31:48 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "libft.h"

static size_t	ft_digitcount(int n)
{
	size_t	size;
	long	num;

	size = 0;
	num = (long)n;
	if (n == 0)
		return (size = 1);
	if (num < 0)
		num = -num;
	while (num > 0)
	{
		num = num / 10;
		size++;
	}
	return (size);
}

char	*ft_itoa(int n)
{
	char	*ar;
	long	num;
	size_t	size;
	size_t	b;

	num = (long)n;
	size = ft_digitcount(n);
	ar = malloc((size + 2) * sizeof(char));
	if (!ar)
		return (NULL);
	b = 0;
	if (n < 0)
	{
		num = -num;
		ar[0] = '-';
		size++;
		b = 1;
	}
	while (size > (0 + b))
	{
		ar[size-- - 1] = (num % 10) + '0';
		num = num / 10;
	}
	ar[ft_digitcount(n) + b] = '\0';
	return (ar);
}
/*
int	main(void)
{
	char	*str = ft_itoa(13);
	printf("%s\n", str);
	free(str);
	return (0);
}*/
