/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:04:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/19 12:07:28 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	wait_for_start(t_data *data)
{
	pthread_mutex_lock(&data->start_mutex);
	while (!data->started)
		pthread_cond_wait(&data->start_cond, &data->start_mutex);
	pthread_mutex_unlock(&data->start_mutex);
}

int	start_coders(t_coder *coders, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		if (pthread_create(&coders[i].coder, NULL, dongling, &coders[i]) != 0)
			return (1);
		i++;
	}
	return (0);
}

void	join_coders(t_coder *coders, int n, t_monitor *mointor)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_join(coders[i].coder, NULL);
		i++;
	}
	pthread_join(mointor->monitor, NULL);
}

void	start_it_up(t_data *data, t_coder *coders, int n)
{
	int	i;

	i = 0;
	pthread_mutex_lock(&data->start_mutex);
	data->start_time = now_ms();
	while (i < n)
	{
		pthread_mutex_lock(&coders[i].compile_mutex);
		coders[i].last_compile_start = data->start_time;
		pthread_mutex_unlock(&coders[i].compile_mutex);
		i++;
	}
	data->started = 1;
	pthread_cond_broadcast(&data->start_cond);
	pthread_mutex_unlock(&data->start_mutex);
}

int	start_the_shi(char **argv)
{
	int			n;
	t_data		data;
	t_dongle	*dongles;
	t_coder		*coders;
	t_monitor	monitor;

	n = atoi(argv[1]);
	if (generate_data(&data, n) != 0)
		return (1);
	dongles = create_dongles(argv, n, &data);
	if (dongles == NULL)
		return (kill_7_billion_data(&data), 1);
	coders = create_coders(argv, n, dongles, &data);
	if (coders == NULL)
		return (kill_7_billion_data(&data), kill_7_billion_dongles(dongles, n),
			1);
	if (start_coders(coders, n) != 0)
		return (kill_them_all(coders, dongles, &data, n), 1);
	start_it_up(&data, coders, n);
	if (create_monitor(&monitor, coders, dongles, &data) != 0)
		return (kill_them_all(coders, dongles, &data, n), 1);
	join_coders(coders, n, &monitor);
	kill_them_all(coders, dongles, &data, n);
	return (0);
}
