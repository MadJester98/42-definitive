/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coord_rotate.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/27 10:07:44 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/27 10:07:47 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	same_rot(t_stack *a, t_stack *b, int a_index, int b_index)
{
	int	same;
	int	rest_a;
	int	rest_b;

	if (a_index < b_index)
		same = a_index;
	else
		same = b_index;
	rest_a = a_index - same;
	rest_b = b_index - same;
	while (same-- > 0)
		rr(a, b);
	while (rest_a-- > 0)
		ra(a);
	while (rest_b-- > 0)
		rb(b);
}

void	same_rev_rot(t_stack *a, t_stack *b, int a_index, int b_index)
{
	int	a_rev;
	int	b_rev;
	int	same;
	int	rest_a;
	int	rest_b;

	a_rev = a->size - a_index;
	b_rev = b->size - b_index;
	if (a_rev < b_rev)
		same = a_rev;
	else
		same = b_rev;
	rest_a = a_rev - same;
	rest_b = b_rev - same;
	while (same-- > 0)
		rrr(a, b);
	while (rest_a-- > 0)
		rra(a);
	while (rest_b-- > 0)
		rrb(b);
}

void	diff_rot(t_stack *a, t_stack *b, int a_index, int b_index)
{
	int	i;

	i = 0;
	if (a_index <= (a->size / 2))
		while (i++ < a_index)
			ra(a);
	else
		while (i++ < (a->size - a_index))
			rra(a);
	i = 0;
	if (b_index <= (b->size / 2))
		while (i++ < b_index)
			rb(b);
	else
		while (i++ < (b->size - b_index))
			rrb(b);
}
