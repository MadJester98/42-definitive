/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   rotate.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:08:47 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:08:48 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	rotate(t_stack *stk)
{
	int	temp;
	int	i;

	if (stk->size < 2)
		return ;
	temp = stk->nums[0];
	i = 0;
	while (i < stk->size - 1)
	{
		stk->nums[i] = stk->nums[i + 1];
		i++;
	}
	stk->nums[stk->size - 1] = temp;
}

void	ra(t_stack *a)
{
	if (a->size < 2)
		return ;
	rotate(a);
	write(1, "ra\n", 3);
}

void	rb(t_stack *b)
{
	if (b->size < 2)
		return ;
	rotate(b);
	write(1, "rb\n", 3);
}

void	rr(t_stack *a, t_stack *b)
{
	if (a->size >= 2)
		rotate(a);
	if (b->size >= 2)
		rotate(b);
	write(1, "rr\n", 3);
}
