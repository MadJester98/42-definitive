/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/16 16:45:59 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/17 11:36:58 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	wake_all_dongles(t_dongle *dongles, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_lock(&dongles[i].mutex);
		pthread_cond_broadcast(&dongles[i].cond);
		pthread_mutex_unlock(&dongles[i].mutex);
		i++;
	}
}

static int	check_coder(t_coder *c, int *done)
{
	int	burned;

	pthread_mutex_lock(&c->compile_mutex);
	*done = c->compiles_done >= c->compiles_required;
	burned = !*done
		&& now_ms() - c->last_compile_start >= c->time_to_burnout;
	pthread_mutex_unlock(&c->compile_mutex);
	return (burned);
}

static void	*burned_pipeline(t_coder *coder, t_monitor *monitor)
{
	print_msg("burned out\n", coder);
	wake_all_dongles(monitor->dongles, monitor->n);
	return (NULL);
}

void	*monitoring(void *arg)
{
	t_monitor	*monitor;
	int			i;
	int			done;
	int			all_done;

	monitor = (t_monitor *)arg;
	while (1)
	{
		i = 0;
		all_done = 1;
		while (i < monitor->n)
		{
			if (check_coder(&monitor->coders[i], &done))
				return (burned_pipeline(&monitor->coders[i], monitor), NULL);
			if (!done)
				all_done = 0;
			i++;
		}
		if (all_done)
			return (NULL);
		usleep(500);
	}
}
