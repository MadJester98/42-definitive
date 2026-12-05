/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rrotate.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:09:00 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:09:04 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rrotate(t_stack *stk)
{
	int	temp;
	int	i;

	if (stk->size < 2)
		return ;
	temp = stk->nums[stk->size - 1];
	i = stk->size - 1;
	while (i > 0)
	{
		stk->nums[i] = stk->nums[i - 1];
		i--;
	}
	stk->nums[0] = temp;
}

void	rra(t_stack *a)
{
	if (a->size < 2)
		return ;
	rrotate(a);
	write(1, "rra\n", 4);
}

void	rrb(t_stack *b)
{
	if (b->size < 2)
		return ;
	rrotate(b);
	write(1, "rrb\n", 4);
}

void	rrr(t_stack *a, t_stack *b)
{
	if (a->size >= 2)
		rrotate(a);
	if (b->size >= 2)
		rrotate(b);
	write(1, "rrr\n", 4);
}
