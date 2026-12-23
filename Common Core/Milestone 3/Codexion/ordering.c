/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ordering.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 12:02:09 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/21 15:44:28 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	top(t_coder *c, t_dongle *d)
{
	if (d->q_size <= 0)
		return (0);
	return (d->queue[0].coder->id == c->id);
}

int	is_lower(t_req a, t_req b)
{
	if (a.key < b.key)
		return (1);
	if (a.key == b.key)
		return (a.coder->id < b.coder->id);
	return (0);
}

long	make_key(t_coder *coder)
{
	long	res;

	if (coder->scheduler == 1)
	{
		pthread_mutex_lock(&coder->data->req_mutex);
		res = coder->data->req_id++;
		pthread_mutex_unlock(&coder->data->req_mutex);
	}
	else
	{
		pthread_mutex_lock(&coder->compile_mutex);
		res = coder->last_compile_start + coder->time_to_burnout;
		pthread_mutex_unlock(&coder->compile_mutex);
	}
	return (res);
}

int	can_go(t_coder *coder)
{
	int	res;

	pthread_mutex_lock(&coder->compile_mutex);
	res = coder->compiles_done < coder->compiles_required;
	pthread_mutex_unlock(&coder->compile_mutex);
	return (res && !stopped(coder->data));
}
