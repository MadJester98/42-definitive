/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printhexaup.c                                   :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/15 11:35:53 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/15 11:35:54 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printhexaup(unsigned long n, int res)
{
	char	*hexcode;

	hexcode = "0123456789ABCDEF";
	if (n >= 16)
		res = ft_printhexaup(n / 16, res);
	res = ft_printchar(hexcode[n % 16], res);
	return (res);
}

int	ft_printhexalow(unsigned long n, int res)
{
	char	*hexcode;

	hexcode = "0123456789abcdef";
	if (n >= 16)
		res = ft_printhexalow(n / 16, res);
	res = ft_printchar(hexcode[n % 16], res);
	return (res);
}
/*
int main (void)
{
	int	num = -42;
	int	test = 0;
	
	printf("\n%d\n", ft_printhexaup(num, test));
	printf("%X\n", num);
	return (0);
}*/
