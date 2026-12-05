/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printstr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/11/29 17:14:24 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/13 12:11:09 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printstr(char *s, int res)
{
	int	i;

	i = 0;
	if (!s)
		return (ft_printstr("(null)", res));
	while (s[i] != '\0')
	{
		res = ft_printchar(s[i], res);
		i++;
	}
	return (res);
}
/*
int	main(void)
{
	char *	str = "parola";
	int		test = 25;

	printf("\n%d\n", ft_printstr(str, test));
	return (0);
}*/
