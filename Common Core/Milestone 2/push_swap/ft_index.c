/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_index.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:08:00 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:08:03 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

int	get_max(t_stack *stk)
{
	int	i;
	int	res;

	i = 0;
	res = INT_MIN;
	while (i < stk->size)
	{
		if (stk->nums[i] > res)
			res = stk->nums[i];
		i++;
	}
	return (res);
}

int	get_min(t_stack *stk)
{
	int	i;
	int	res;

	i = 0;
	res = INT_MAX;
	while (i < stk->size)
	{
		if (stk->nums[i] < res)
			res = stk->nums[i];
		i++;
	}
	return (res);
}

int	get_index(t_stack *stk, int elem)
{
	int	i;

	i = 0;
	while (i < stk->size)
	{
		if (stk->nums[i] == elem)
			return (i);
		i++;
	}
	return (-1);
}

int	b_interval(int elem, t_stack *b)
{
	int	i;

	i = 1;
	if (elem > get_max(b) || elem < get_min(b))
	{
		i = get_index(b, get_max(b));
		if (i == -1)
			return (0);
		return (i);
	}
	while (i < b->size)
	{
		if (elem < b->nums[i - 1] && elem > b->nums[i])
			return (i);
		i++;
	}
	return (0);
}

int	cheap_index(t_stack *a, t_stack *b)
{
	int	i;
	int	cost;
	int	best_cost;
	int	index;

	i = 0;
	best_cost = calc_cost(a, b, i);
	index = 0;
	while (i < a->size)
	{
		cost = calc_cost(a, b, i);
		if (cost < 0)
		{
			i++;
			continue ;
		}
		if (cost < best_cost)
		{
			best_cost = cost;
			index = i;
		}
		i++;
	}
	return (index);
}
