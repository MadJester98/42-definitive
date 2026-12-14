/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   start.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 11:04:31 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/10 16:08:04 by aldel-lu         ###   ########.fr       */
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

void	start_coders(t_coder *coders, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_create(&coders[i].coder, NULL, dongling, &coders[i]);
		i++;
	}
}

void	join_coders(t_coder *coders, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_join(coders[i].coder, NULL);
		i++;
	}
}

void	start_it_up(t_data *data)
{
	pthread_mutex_lock(&data->start_mutex);
	data->start_time = now_ms();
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

	n = atoi(argv[1]);
	if (generate_data(&data) != 0)
		return (1);
	dongles = create_dongles(argv, n, &data);
	coders = create_coders(argv, n, dongles, &data);
	start_coders(coders, n);
	start_it_up(&data);
	join_coders(coders, n);
	// whatever next function I need to continue;
	kill_them_all(coders, dongles, &data, n);
	return (0);
}
