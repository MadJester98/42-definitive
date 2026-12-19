/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:56:57 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/19 15:26:20 by aldel-lu         ###   ########.fr       */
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

static void	init_dongle(t_dongle *d, char **argv, int i, t_data *data)
{
	d->id = i;
	d->dongle_cooldown = atoi(argv[7]);
	d->taken = 0;
	d->av_at = 0;
	d->data = data;
	d->q_size = 0;
}

t_dongle	*create_dongles(char **argv, int n, t_data *data)
{
	int			i;
	t_dongle	*res;

	i = 0;
	res = malloc(n * sizeof(t_dongle));
	if (!res)
		return (NULL);
	while (i < n)
	{
		init_dongle(&res[i], argv, i, data);
		if (pthread_mutex_init(&res[i].mutex, NULL) != 0)
			return (kill_7_billion_dongles(res, i), NULL);
		if (pthread_cond_init(&res[i].cond, NULL) != 0)
			return (pthread_mutex_destroy(&res[i].mutex),
				kill_7_billion_dongles(res, i), NULL);
		i++;
	}
	return (res);
}

static int	init_coder(t_coder *coder, char **argv, int d, t_data *data)
{
	coder->id = d;
	coder->time_to_burnout = atoi(argv[2]);
	coder->time_to_compile = atoi(argv[3]);
	coder->time_to_debug = atoi(argv[4]);
	coder->time_to_refactor = atoi(argv[5]);
	coder->compiles_required = atoi(argv[6]);
	coder->compiles_done = 0;
	coder->data = data;
	if (strcmp(argv[8], "fifo") == 0)
		coder->scheduler = 1;
	else
		coder->scheduler = 0;
	return (pthread_mutex_init(&coder->compile_mutex, NULL));
}

t_coder	*create_coders(char **argv, int num, t_dongle *dongles, t_data *data)
{
	int		d;
	t_coder	*res;

	d = 0;
	res = malloc(num * sizeof(t_coder));
	if (!res)
		return (NULL);
	while (d < num)
	{
		if (init_coder(&res[d], argv, d, data) != 0)
			return (kill_7_billion_coders(res, d), NULL);
		res[d].l_dongle = &dongles[d];
		if (d != num - 1)
			res[d].r_dongle = &dongles[d + 1];
		else
			res[d].r_dongle = &dongles[0];
		d++;
	}
	return (res);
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
