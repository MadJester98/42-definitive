/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   create.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:56:57 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/23 11:36:34 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	init_dongle(t_dongle *d, char **argv, int i, t_data *data)
{
	d->id = i;
	d->dongle_cooldown = atoi(argv[7]);
	d->taken = 0;
	d->av_at = 0;
	d->data = data;
	d->q_size = 0;
}

t_dongle	*create_dongles(char **argv, t_data *data)
{
	int			i;
	t_dongle	*res;

	i = 0;
	res = malloc(data->n * sizeof(t_dongle));
	if (!res)
		return (NULL);
	while (i < data->n)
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

t_coder	*create_coders(char **argv, t_dongle *dongles, t_data *data)
{
	int		d;
	t_coder	*res;

	d = 0;
	res = malloc(data->n * sizeof(t_coder));
	if (!res)
		return (NULL);
	while (d < data->n)
	{
		if (init_coder(&res[d], argv, d, data) != 0)
			return (kill_7_billion_coders(res, d), NULL);
		res[d].l_dongle = &dongles[d];
		if (d != data->n - 1)
			res[d].r_dongle = &dongles[d + 1];
		else
			res[d].r_dongle = &dongles[0];
		d++;
	}
	return (res);
}
