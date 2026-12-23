/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:04:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/23 16:06:12 by aldel-lu         ###   ########.fr       */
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

int	start_coders(t_coder *coders, int n, int *created)
{
	*created = 0;
	while (*created < n)
	{
		if (pthread_create(&coders[*created].coder, NULL, dongling,
				&coders[*created]) != 0)
			return (1);
		(*created)++;
	}
	return (0);
}

void	join_c(t_coder *coders, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_join(coders[i].coder, NULL);
		i++;
	}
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
	int			created;
	t_data		data;
	t_dongle	*dongles;
	t_coder		*coders;
	t_monitor	monitor;

	if (generate_data(&data, atoi(argv[1])) != 0)
		return (1);
	dongles = create_dongles(argv, &data);
	if (dongles == NULL)
		return (kill_data(&data), 1);
	coders = create_coders(argv, dongles, &data);
	if (coders == NULL)
		return (kill_data(&data), kill_7_billion_dongles(dongles, data.n), 1);
	if (start_coders(coders, data.n, &created) != 0)
		return (set_stop(&data), start_it_up(&data, coders, data.n),
			join_c(coders, created), kill_them_all(coders, dongles, &data), 1);
	start_it_up(&data, coders, data.n);
	if (create_monitor(&monitor, coders, dongles, &data) != 0)
		return (set_stop(&data), wake_all_dongles(dongles, data.n),
			join_c(coders, data.n), kill_them_all(coders, dongles, &data), 1);
	join_c(coders, created);
	pthread_join(monitor.monitor, NULL);
	return (kill_them_all(coders, dongles, &data), 0);
}
