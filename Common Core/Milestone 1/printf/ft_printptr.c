/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printptr.c                                      :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 16:20:03 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/14 16:20:04 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printptr(void *ptr, int res)
{
	unsigned long	memo;

	memo = (unsigned long)ptr;
	if (!ptr)
		return (ft_printstr("(nil)", res));
	res = ft_printstr("0x", res);
	res = ft_printhexalow(memo, res);
	return (res);
}
