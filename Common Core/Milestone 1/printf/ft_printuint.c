/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printunsigned.c                                 :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/14 12:10:19 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/14 12:10:21 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "ft_printf.h"

int	ft_printuint(int n, int res)
{
	if (n >= 0)
		return (ft_printnbr(n, res));
	else
		return (ft_printnbr(4294967295 + n + 1, res));
}
