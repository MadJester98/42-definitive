/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_work.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alex <alex@student.42.fr>                  +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:03:35 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/20 17:16:50 by alex             ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

// static int	gimme_dongle(t_dongle *d, t_coder *c)
// {
// 	struct timespec	ts;

// 	pthread_mutex_lock(&d->mutex);
// 	push_request(c, d);
// 	while ((d->taken || !top(c, d) || now_ms() < d->av_at) && !stopped(d->data))
// 	{
// 		if (d->taken || !top(c, d))
// 			pthread_cond_wait(&d->cond, &d->mutex);
// 		else
// 		{
// 			ts.tv_sec = d->av_at / 1000;
// 			ts.tv_nsec = (d->av_at % 1000) * 1000000;
// 			pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
// 		}
// 	}
// 	if (stopped(d->data))
// 		return (pthread_mutex_unlock(&d->mutex), 1);
// 	d->taken = 1;
// 	pop_req(d);
// 	return (pthread_mutex_unlock(&d->mutex), 0);
// }

static void	yeet_dongle(t_dongle *d)
{
	pthread_mutex_lock(&d->mutex);
	d->taken = 0;
	d->av_at = now_ms() + d->dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}

static long	make_key(t_coder *coder)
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

static int	lock_pair(t_dongle *first, t_dongle *second)
{
	pthread_mutex_lock(&first->mutex);
	if (first != second)
		return (pthread_mutex_lock(&second->mutex), 1);
	return (0);
}

static void	unlock_pair(t_dongle *first, t_dongle *second)
{
	pthread_mutex_unlock(&first->mutex);
	if (first != second)
		pthread_mutex_unlock(&second->mutex);
}

static int	pair_ready(t_coder *c, t_dongle *f, t_dongle *s)
{
	long	now;

	now = now_ms();
	return (!f->taken && !s->taken && top(c, f) && top(c, s)
		&& now >= f->av_at && now >= s->av_at);
}

static int	take_pair(t_dongle *f, t_dongle *s, t_coder *c, int diff_d)
{
	f->taken = 1;
	s->taken = 1;
	pop_req(f);
	if (diff_d)
		pop_req(s);
	unlock_pair(f, s);
	print_msg("has taken a dongle\n", c);
	if (diff_d)
		print_msg("has taken a dongle\n", c);
	return (0);
}

static int	get_dongles(t_dongle *first, t_dongle *second, t_coder *coder)
{
	long	key;
	int		diff_d;

	key = make_key(coder);
	diff_d = lock_pair(first, second);
	push_request(coder, first, key);
	if (diff_d)
		push_request(coder, second, key);
	unlock_pair(first, second);
	while (1)
	{
		lock_pair(first, second);
		if (stopped(coder->data))
			return (unlock_pair(first, second), 1);
		if (pair_ready(coder, first, second))
			return (take_pair(first, second, coder, diff_d));
		unlock_pair(first, second);
		usleep(500);
	}
}

static int	can_go(t_coder *coder)
{
	int	res;

	pthread_mutex_lock(&coder->compile_mutex);
	res = coder->compiles_done < coder->compiles_required;
	pthread_mutex_unlock(&coder->compile_mutex);
	return (res && !stopped(coder->data));
}

static void	dongling_pt2(t_coder *coder)
{
	pthread_mutex_lock(&coder->compile_mutex);
	coder->last_compile_start = now_ms();
	pthread_mutex_unlock(&coder->compile_mutex);
	print_msg("is compiling\n", coder);
	ms_sleep(coder->time_to_compile, coder->data);
	pthread_mutex_lock(&coder->compile_mutex);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->compile_mutex);
	yeet_dongle(coder->l_dongle);
	yeet_dongle(coder->r_dongle);
	print_msg("is debugging\n", coder);
	ms_sleep(coder->time_to_debug, coder->data);
	print_msg("is refactoring\n", coder);
	ms_sleep(coder->time_to_refactor, coder->data);
}

void	*dongling(void *arg)
{
	t_coder	*coder;
	int		fail;

	coder = (t_coder *)arg;
	wait_for_start(coder->data);
	while (can_go(coder))
	{
		if (coder->l_dongle->id < coder->r_dongle->id)
			fail = get_dongles(coder->l_dongle, coder->r_dongle, coder);
		else
			fail = get_dongles(coder->r_dongle, coder->l_dongle, coder);
		if (fail)
			break ;
		dongling_pt2(coder);
	}
	return (NULL);
}
