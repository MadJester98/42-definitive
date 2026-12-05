/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   checks.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:06:16 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:06:21 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	check_num(char *elem)
{
	int	i;

	i = 0;
	if (elem[0] == '-' && elem[1] != '\0' && elem[1] != '0')
		i++;
	while (elem[i])
	{
		if (!ft_isdigit(elem[i]))
			return (0);
		i++;
	}
	return (1);
}

int	checkeroni(char **input)
{
	int	i;
	int	j;

	i = 1;
	j = 1;
	while (input[i])
	{
		if (!check_num(input[i]))
			return (0);
		i++;
	}
	while (input[j])
	{
		i = 1;
		while (input[i])
		{
			if (!ft_strcmp(input[i], input[j]) && i != j)
				return (0);
			i++;
		}
		j++;
	}
	return (1);
}

int	check_atoi_limits(char *str)
{
	int		i;
	long	res;
	int		sign;

	i = 0;
	res = 0;
	sign = 1;
	while (str[i] == 32 || (str[i] >= 9 && str[i] <= 13))
		i++;
	if (str[i] == '+' || str[i] == '-')
	{
		if (str[i] == '-')
			sign = -1;
		i++;
	}
	while (str[i] >= '0' && str[i] <= '9')
	{
		res = res * 10 + (str[i] - '0');
		i++;
	}
	res *= sign;
	if (res < INT_MIN || res > INT_MAX)
		return (0);
	return (1);
}

int	check_atoi(char **argv)
{
	int	i;

	i = 1;
	while (argv[i])
	{
		if (argv[i][0] == '0' && argv[i][1] != '\0')
			return (0);
		if (!check_atoi_limits(argv[i]))
			return (0);
		i++;
	}
	return (1);
}

int	check_sort(t_stack *a, t_stack *b)
{
	int	i;

	i = 0;
	if (b->size != 0)
		return (0);
	if (a->size <= 1)
		return (1);
	while (i < a->size - 1)
	{
		if (a->nums[i] < a->nums[i + 1])
			i++;
		else
			return (0);
	}
	return (1);
}
