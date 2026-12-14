/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_work.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:03:35 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/14 17:07:50 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	is_stopped(t_data *data)
{
	int	res;

	pthread_mutex_lock(&data->stop_mutex);
	res = data->stop;
	pthread_mutex_unlock(&data->stop_mutex);
	return (res);
}

static int	gimme_dongle(t_dongle *d)
{
	struct timespec	ts;

	pthread_mutex_lock(&d->mutex);
	while ((d->taken || now_ms() < d->available_at)
		&& !is_stopped(d->data))
	{
		if (d->taken)
			pthread_cond_wait(&d->cond, &d->mutex);
		else
		{
			ts.tv_sec = d->available_at / 1000;
			ts.tv_nsec = (d->available_at % 1000) * 1000000;
			pthread_cond_timedwait(&d->cond, &d->mutex, &ts);
		}
	}
	if (is_stopped(d->data))
	{
		pthread_mutex_unlock(&d->mutex);
		return (1);
	}
	d->taken = 1;
	pthread_mutex_unlock(&d->mutex);
	return (0);
}

static void	yeet_dongle(t_dongle *d)
{
	pthread_mutex_lock(&d->mutex);
	d->taken = 0;
	d->available_at = now_ms() + d->dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}

static int	gimmegimme_dongle(t_dongle *first, t_dongle *second, t_coder *coder)
{
	if (gimme_dongle(first) != 0)
		return (1);
	print_msg("has taken a dongle\n", coder);
	if (gimme_dongle(second) != 0)
		return (yeet_dongle(first), 1);
	print_msg("has taken a dongle\n", coder);
	return (0);
}

void	*dongling(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	wait_for_start(coder->data);
	while (coder->compiles_done < coder->compiles_required
		&& !is_stopped(coder->data))
	{
		if (coder->l_dongle->id < coder->r_dongle->id)
			gimmegimme_dongle(coder->l_dongle, coder->r_dongle, coder);
		else
			gimmegimme_dongle(coder->r_dongle, coder->l_dongle, coder);
		print_msg("is compiling\n", coder);
		ms_sleep(coder->time_to_compile);
		coder->compiles_done++;
		yeet_dongle(coder->l_dongle);
		yeet_dongle(coder->r_dongle);
		print_msg("is debugging\n", coder);
		ms_sleep(coder->time_to_debug);
		print_msg("is refactoring\n", coder);
		ms_sleep(coder->time_to_refactor);
	}
	return (NULL);
}
