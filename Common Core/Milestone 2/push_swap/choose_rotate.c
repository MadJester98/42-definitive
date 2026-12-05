/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   choose_rotate.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:07:12 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:07:22 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	choose_rotate_min_a(t_stack *stk)
{
	int	min;
	int	index;

	min = get_min(stk);
	index = get_index(stk, min);
	if (index < 0)
		return ;
	if (index > (stk->size / 2))
		while (stk->nums[0] != min)
			rra(stk);
	else
		while (stk->nums[0] != min)
			ra(stk);
}

void	choose_rotate_a(t_stack *stk, int elem)
{
	int	i;

	i = 0;
	while (!fits_between_a(stk->nums[i], stk->nums[i + 1], elem))
		i++;
	if (i + 1 > stk->size / 2)
		while (!(elem < stk->nums[0] && elem > stk->nums[stk->size - 1]))
			rra(stk);
	else
		while (!(elem < stk->nums[0] && elem > stk->nums[stk->size - 1]))
			ra(stk);
}

int	fits_between_a(int prev, int next, int elem)
{
	if (prev < next)
		return (elem > prev && elem < next);
	else
		return (elem > prev || elem < next);
}

int	calc_cost(t_stack *a, t_stack *b, int a_index)
{
	int	count_a;
	int	count_b;
	int	b_index;
	int	flag;

	b_index = b_interval(a->nums[a_index], b);
	if (b_index < 0)
		return (-1);
	flag = 1;
	if (a_index <= (a->size / 2))
		count_a = a_index;
	else
	{
		count_a = a->size - a_index;
		flag *= -1;
	}
	if (b_index <= (b->size / 2))
		count_b = b_index;
	else
	{
		count_b = b->size - b_index;
		flag *= -1;
	}
	return (calc_cost_sum(count_a, count_b, flag));
}

int	calc_cost_sum(int count_a, int count_b, int flag)
{
	int	res;

	res = 0;
	if (flag > 0)
	{
		if (count_a >= count_b)
			res = count_a;
		else
			res = count_b;
	}
	else
		res = count_a + count_b;
	return (res);
}
