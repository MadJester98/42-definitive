/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:08:35 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:08:37 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	push(t_stack *stk1, t_stack *stk2)
{
	int	i;

	i = stk2->size;
	while (i > 0)
	{
		stk2->nums[i] = stk2->nums[i - 1];
		i--;
	}
	stk2->nums[0] = stk1->nums[0];
	stk2->size++;
	i = 0;
	while (i < stk1->size - 1)
	{
		stk1->nums[i] = stk1->nums[i + 1];
		i++;
	}
	stk1->size--;
}

void	pa(t_stack *a, t_stack *b)
{
	if (b->size == 0)
		return ;
	push(b, a);
	write(1, "pa\n", 3);
}

void	pb(t_stack *a, t_stack *b)
{
	if (a->size == 0)
		return ;
	push(a, b);
	write(1, "pb\n", 3);
}
