/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/18 12:03:25 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/19 15:33:06 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	swap_in_heap(t_req *a, t_req *b)
{
	t_req	temp;

	temp = *a;
	*a = *b;
	*b = temp;
}

static void	sift_up(t_dongle *dongle, int i)
{
	while (i > 0 && is_lower(dongle->queue[i], dongle->queue[(i - 1) / 2]))
	{
		swap_in_heap(&dongle->queue[i], &dongle->queue[(i - 1) / 2]);
		i = (i - 1) / 2;
	}
}

static void	sift_down(t_dongle *d, int i)
{
	int	smallest;
	int	left;
	int	right;

	left = 2 * i + 1;
	if (left >= d->q_size)
		return ;
	smallest = left;
	right = 2 * i + 2;
	if (right < d->q_size && is_lower(d->queue[right], d->queue[left]))
		smallest = right;
	if (!is_lower(d->queue[smallest], d->queue[i]))
		return ;
	swap_in_heap(&d->queue[i], &d->queue[smallest]);
	sift_down(d, smallest);
}

void	push_request(t_coder *coder, t_dongle *dongle, long key)
{
	t_req	res;
	int		i;

	i = 0;
	while (i < dongle->q_size)
	{
		if (dongle->queue[i].coder->id == coder->id)
			return ;
		i++;
	}
	if (dongle->q_size >= HEAP_CAP)
		return ;
	res.coder = coder;
	res.key = key;
	dongle->queue[dongle->q_size++] = res;
	sift_up(dongle, dongle->q_size - 1);
}

void	pop_req(t_dongle *dongle)
{
	if (dongle->q_size <= 0)
		return ;
	dongle->queue[0] = dongle->queue[dongle->q_size - 1];
	dongle->q_size--;
	sift_down(dongle, 0);
}
