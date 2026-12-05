/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printnbr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 17:24:16 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/13 12:11:23 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printnbr(long long n, int res)
{
	char	c;

	if (n == -2147483648)
		return (res = ft_printstr("-2147483648", res));
	if (n < 0)
	{
		res = ft_printchar('-', res);
		n = -n;
	}
	if (n >= 10)
	{
		res = ft_printnbr((n / 10), res);
		res = ft_printnbr((n % 10), res);
	}
	else
	{
		c = n + '0';
		res = ft_printchar(c, res);
	}
	return (res);
}
/*
int		main(void)
{
	int	nbr = -2147483648;
	int	test = 0;

	printf("\n%d\n", ft_printnbr(nbr, test));
	return (0);
}*/
