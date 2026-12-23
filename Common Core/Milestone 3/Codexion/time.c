/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:57:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/23 11:10:42 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	stopped(t_data *data)
{
	int	res;

	pthread_mutex_lock(&data->stop_mutex);
	res = data->stop;
	pthread_mutex_unlock(&data->stop_mutex);
	return (res);
}

void	ms_sleep(long ms, t_data *data)
{
	long	end;

	end = now_ms() + ms;
	while (now_ms() < end && !stopped(data))
		usleep(500);
}

void	sleep_until(long target, t_data *data)
{
	while (now_ms() < target && !stopped(data))
		usleep(200);
}

void	print_msg(char *msg, t_coder *coder)
{
	int	burn;

	pthread_mutex_lock(&coder->data->print);
	burn = strcmp(msg, "burned out\n") == 0;
	if (!burn && stopped(coder->data))
		return (pthread_mutex_unlock(&coder->data->print), (void)0);
	if (burn)
	{
		pthread_mutex_lock(&coder->data->stop_mutex);
		coder->data->stop = 1;
		pthread_mutex_unlock(&coder->data->stop_mutex);
	}
	printf("%ld %d %s", (now_ms() - coder->data->start_time),
		(coder->id + 1), msg);
	pthread_mutex_unlock(&coder->data->print);
}
