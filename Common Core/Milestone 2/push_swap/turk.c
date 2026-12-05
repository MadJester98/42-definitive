/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   turk.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:09:41 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 15:33:04 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	the_sort_tm(t_stack *a, t_stack *b)
{
	if (a->size == 1 && b->size == 0)
		return ;
	if (check_sort(a, b))
		return ;
	else if (a->size == 2 && b->size == 0 && a->nums[0] > a->nums[1])
		sa(a);
	else if (a->size == 3 && b->size == 0)
		sorthree(a);
	else if (a->size == 4 && b->size == 0)
		sortfour(a, b);
	else
		turk_sort(a, b);
}

void	turk_sort(t_stack *a, t_stack *b)
{
	int	a_ind;
	int	b_ind;

	pb(a, b);
	pb(a, b);
	while (a->size > 3)
	{
		a_ind = cheap_index(a, b);
		b_ind = b_interval(a->nums[a_ind], b);
		barrel_rot(a, b, a_ind, b_ind);
		pb(a, b);
	}
	sorthree(a);
	while (b->size > 0)
	{
		if (b->nums[0] > get_max(a) || b->nums[0] < get_min(a))
			choose_rotate_min_a(a);
		else
			choose_rotate_a(a, b->nums[0]);
		pa(a, b);
	}
	choose_rotate_min_a(a);
}

void	barrel_rot(t_stack *a, t_stack *b, int a_index, int b_index)
{
	int	rev_a_flag;
	int	rev_b_flag;

	rev_a_flag = (a_index > a->size / 2);
	rev_b_flag = (b_index > b->size / 2);
	if (rev_a_flag == rev_b_flag)
	{
		if (!rev_a_flag)
			same_rot(a, b, a_index, b_index);
		else
			same_rev_rot(a, b, a_index, b_index);
	}
	else
		diff_rot(a, b, a_index, b_index);
}

void	sorthree(t_stack *stk)
{
	int	i;
	int	index;
	int	max;

	i = 0;
	index = 0;
	max = get_max(stk);
	while (i < stk->size)
	{
		if (stk->nums[i] == max)
			index = i;
		i++;
	}
	if (index == 0)
		ra(stk);
	else if (index == 1)
		rra(stk);
	if (stk->nums[0] > stk->nums[1])
		sa(stk);
}

void	sortfour(t_stack *a, t_stack *b)
{
	pb(a, b);
	sorthree(a);
	if (b->nums[0] > get_max(a) || b->nums[0] < get_min(a))
		choose_rotate_min_a(a);
	else
		choose_rotate_a(a, b->nums[0]);
	pa(a, b);
	choose_rotate_min_a(a);
}
