/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printchar.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 17:11:24 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/13 12:10:53 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printchar(char c, int res)
{
	write(1, &c, 1);
	res++;
	return (res);
}
/*
int	main(void)
{
	char	c = '6';
	int		test = 20;

	printf(" %d\n", ft_printchar(c, test));
	return (0);
}*/
