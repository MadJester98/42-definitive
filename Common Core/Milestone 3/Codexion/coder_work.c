/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder_work.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:03:35 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/03 18:55:29 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	gimme_dongle(t_dongle *d)
{
	struct timespec	ts;

	pthread_mutex_lock(&d->mutex);
	while ((d->taken || now_ms() < d->available_at) && !is_stopped) // to fix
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
	d->taken = 1;
	pthread_mutex_unlock(&d->mutex);
}

static void	yeet_dongle(t_dongle *d)
{
	pthread_mutex_lock(&d->mutex);
	d->taken = 0;
	d->available_at = now_ms() + d->dongle_cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->mutex);
}

static void	gimmegimme_dongle(t_dongle *first, t_dongle *second)
{
	gimme_dongle(first);
	gimme_dongle(second);
}

void	*dongling(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	wait_for_start(coder->data);
	while (coder->compiles_done < coder->compiles_required
		&& !is_stopped(coder->data->stop))
	{
		if (coder->l_dongle->id < coder->r_dongle->id)
			gimmegimme_dongle(coder->l_dongle, coder->r_dongle);
		else
			gimmegimme_dongle(coder->r_dongle, coder->l_dongle);
		printf("%d is compiling\n", coder->id);
		ms_sleep(coder->time_to_compile);
		coder->compiles_done++;
		yeet_dongle(coder->l_dongle);
		yeet_dongle(coder->r_dongle);
		printf("%d is debugging\n", coder->id);
		ms_sleep(coder->time_to_debug);
		printf("%d is refactoring\n", coder->id);
		ms_sleep(coder->time_to_refactor);
	}
	return (NULL);
}
