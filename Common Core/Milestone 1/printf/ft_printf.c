/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 12:11:34 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/13 12:11:40 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

static int	conversion_handle(char type, int res, va_list content)
{
	if (type == 'c')
		return (ft_printchar(va_arg(content, int), res));
	else if (type == 's')
		return (ft_printstr(va_arg(content, char *), res));
	else if (type == 'p')
		return (ft_printptr(va_arg(content, void *), res));
	else if (type == 'd' || type == 'i')
		return (ft_printnbr(va_arg(content, int), res));
	else if (type == 'u')
		return (ft_printuint(va_arg(content, int), res));
	else if (type == 'x')
		return (ft_printhexalow(va_arg(content, unsigned int), res));
	else if (type == 'X')
		return (ft_printhexaup(va_arg(content, unsigned int), res));
	else if (type == '%')
		return (ft_printchar('%', res));
	return (res);
}

int	ft_printf(const char *quote, ...)
{
	va_list	content;
	int		res;
	int		i;

	res = 0;
	i = 0;
	if (!quote)
		return (-1);
	va_start(content, quote);
	while (quote[i])
	{
		if (quote[i] == '%' && quote[i + 1])
			res = conversion_handle(quote[++i], res, content);
		else
			res = ft_printchar(quote[i], res);
		i++;
	}
	va_end(content);
	return (res);
}
