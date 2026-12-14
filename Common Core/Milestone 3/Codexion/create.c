/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:56:57 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/10 16:19:24 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	generate_data(t_data *data)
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
	data->started = 0;
	data->stop = 0;
	return (0);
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
		res[i].id = i;
		res[i].dongle_cooldown = atoi(argv[7]);
		res[i].taken = 0;
		res[i].available_at = 0;
		res[i].data = data;
		if (pthread_mutex_init(&res[i].mutex, NULL) != 0)
			return (kill_7_billion_dongles(res, i), NULL);
		if (pthread_cond_init(&res[i].cond, NULL) != 0)
		{
			pthread_mutex_destroy(&res[i].mutex);
			return (kill_7_billion_dongles(res, i), NULL);
		}
		i++;
	}
	return (res);
}

//num = atoi(argv[1])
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
		res[d].id = d;
		res[d].time_to_burnout = atoi(argv[2]);
		res[d].time_to_compile = atoi(argv[3]);
		res[d].time_to_debug = atoi(argv[4]);
		res[d].time_to_refactor = atoi(argv[5]);
		res[d].compiles_required = atoi(argv[6]);
		res[d].l_dongle = &dongles[d];
		if (d != num - 1)
			res[d].r_dongle = &dongles[d + 1];
		else
			res[d].r_dongle = &dongles[0];
		res[d].compiles_done = 0;
		res[d].data = data;
		d++;
	}
	return (res);
}

