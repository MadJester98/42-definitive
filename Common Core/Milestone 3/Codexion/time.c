/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:57:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/03 18:50:26 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	now_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

void	ms_sleep(long ms)
{
	long	end;

	end = now_ms() + ms;
	while (now_ms() < end)
		usleep(500);
}

int	is_stopped(t_data *data)
{
	int	res;

	pthread_mutex_lock(&data->stop_mutex);
	res = data->stop;
	pthread_mutex_unlock(&data->stop_mutex);
	return (res);
}
