/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_printf.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/01/13 12:49:47 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/01/13 12:49:49 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef FT_PRINTF_H
# define FT_PRINTF_H

# include <unistd.h>
# include <stdlib.h>
# include <stdarg.h>
# include <stdio.h>

int	ft_printf(const char *quote, ...);
int	ft_printchar(char c, int res);
int	ft_printstr(char *s, int res);
int	ft_printnbr(long long n, int res);
int	ft_printuint(int n, int res);
int	ft_printptr(void *ptr, int res);
int	ft_printhexalow(unsigned long n, int res);
int	ft_printhexaup(unsigned long n, int res);

#endif
