/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_work.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:03:35 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/21 15:44:19 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	gimme_dongle(t_dongle *d, t_coder *c)
{
	struct timespec	ts;
	long			key;

	key = make_key(c);
	pthread_mutex_lock(&d->mutex);
	push_request(c, d, key);
	while ((d->taken || !top(c, d) || now_ms() < d->av_at) && !stopped(d->data))
	{
		if (d->taken || !top(c, d))
			pthread_cond_wait(&d->cond, &d->mutex);
		else
		{
			ts.tv_sec = d->av_at / 1000;
			ts.tv_nsec = (d->av_at % 1000) * 1000000;
			pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
		}
	}
	if (stopped(d->data))
		return (pthread_mutex_unlock(&d->mutex), 1);
	d->taken = 1;
	pop_req(d);
	return (pthread_mutex_unlock(&d->mutex), 0);
}

static void	yeet_dongle(t_dongle *d)
{
	pthread_mutex_lock(&d->mutex);
	d->taken = 0;
	d->av_at = now_ms() + d->dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}

static int	get_dongles(t_dongle *first, t_dongle *second, t_coder *coder)
{
	if (gimme_dongle(first, coder) != 0)
		return (1);
	print_msg("has taken a dongle\n", coder);
	if (gimme_dongle(second, coder) != 0)
		return (yeet_dongle(first), 1);
	print_msg("has taken a dongle\n", coder);
	return (0);
}

static void	dongling_pt2(t_coder *coder)
{
	long	start;

	pthread_mutex_lock(&coder->compile_mutex);
	start = now_ms();
	coder->last_compile_start = start;
	pthread_mutex_unlock(&coder->compile_mutex);
	print_msg("is compiling\n", coder);
	sleep_until(start + coder->time_to_compile, coder->data);
	pthread_mutex_lock(&coder->compile_mutex);
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->compile_mutex);
	yeet_dongle(coder->l_dongle);
	yeet_dongle(coder->r_dongle);
	print_msg("is debugging\n", coder);
	sleep_until(start + coder->time_to_compile + coder->time_to_debug,
		coder->data);
	print_msg("is refactoring\n", coder);
	sleep_until(start + coder->time_to_compile + coder->time_to_debug
		+ coder->time_to_refactor, coder->data);
}

void	*dongling(void *arg)
{
	t_coder	*coder;
	int		fail;

	coder = (t_coder *)arg;
	wait_for_start(coder->data);
	if (coder->id % 2)
		usleep(1000);
	while (can_go(coder))
	{
		if (coder->id % 2 == 1)
			fail = get_dongles(coder->l_dongle, coder->r_dongle, coder);
		else
			fail = get_dongles(coder->r_dongle, coder->l_dongle, coder);
		if (fail)
			break ;
		dongling_pt2(coder);
	}
	return (NULL);
}
