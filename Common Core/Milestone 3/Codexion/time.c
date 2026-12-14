/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:57:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/14 17:06:34 by aldel-lu         ###   ########.fr       */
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

void	print_msg(char *msg, t_coder *coder)
{
	pthread_mutex_lock(&coder->data->print);
	printf("%ld %d %s", (now_ms() - coder->data->start_time), coder->id, msg);
	pthread_mutex_unlock(&coder->data->print);
}
