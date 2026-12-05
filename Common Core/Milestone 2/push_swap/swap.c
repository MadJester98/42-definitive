/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   swap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:09:24 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:09:26 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	swap(t_stack *stk)
{
	int	temp;

	if (stk->size < 2)
		return ;
	temp = stk->nums[1];
	stk->nums[1] = stk->nums[0];
	stk->nums[0] = temp;
}

void	sa(t_stack *a)
{
	if (a->size < 2)
		return ;
	swap(a);
	write(1, "sa\n", 3);
}

void	sb(t_stack *b)
{
	if (b->size < 2)
		return ;
	swap(b);
	write(1, "sb\n", 3);
}

void	ss(t_stack *a, t_stack *b)
{
	if (a->size >= 2)
		swap(a);
	if (b->size >= 2)
		swap(b);
	write(1, "ss\n", 3);
}
