/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create_2.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/21 15:50:47 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/21 15:51:46 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	generate_data_2(t_data *data, int n)
{
	if (pthread_mutex_init(&data->req_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->start_mutex);
		pthread_cond_destroy(&data->start_cond);
		pthread_mutex_destroy(&data->stop_mutex);
		pthread_mutex_destroy(&data->print);
		return (1);
	}
	data->n = n;
	data->req_id = 0;
	data->started = 0;
	data->stop = 0;
	return (0);
}

int	generate_data(t_data *data, int n)
{
	if (pthread_mutex_init(&data->start_mutex, NULL) != 0)
		return (1);
	if (pthread_cond_init(&data->start_cond, NULL) != 0)
	{
		pthread_mutex_destroy(&data->start_mutex);
		return (1);
	}
	if (pthread_mutex_init(&data->stop_mutex, NULL) != 0)
	{
		pthread_mutex_destroy(&data->start_mutex);
		pthread_cond_destroy(&data->start_cond);
		return (1);
	}
	if (pthread_mutex_init(&data->print, NULL) != 0)
	{
		pthread_mutex_destroy(&data->start_mutex);
		pthread_cond_destroy(&data->start_cond);
		pthread_mutex_destroy(&data->stop_mutex);
		return (1);
	}
	return (generate_data_2(data, n));
}

int	create_monitor(t_monitor *monitor, t_coder *coders, t_dongle *dongles,
		t_data *data)
{
	monitor->coders = coders;
	monitor->dongles = dongles;
	monitor->data = data;
	monitor->n = data->n;
	if (pthread_create(&monitor->monitor, NULL, monitoring, monitor) != 0)
		return (1);
	return (0);
}
