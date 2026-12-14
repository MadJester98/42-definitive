/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   kill.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/02 10:57:01 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/14 16:34:13 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	kill_7_billion_coders(t_coder *coders)
{
	free(coders);
}

void	kill_7_billion_dongles(t_dongle *dongles, int n)
{
	int	i;

	i = 0;
	while (i < n)
	{
		pthread_mutex_destroy(&dongles[i].mutex);
		pthread_cond_destroy(&dongles[i].cond);
		i++;
	}
	free(dongles);
}

void	kill_7_billion_data(t_data *data)
{
	pthread_mutex_destroy(&data->start_mutex);
	pthread_cond_destroy(&data->start_cond);
	pthread_mutex_destroy(&data->stop_mutex);
	pthread_mutex_destroy(&data->print);
}

void	kill_them_all(t_coder *coders, t_dongle *dongles, t_data *data, int n)
{
	kill_7_billion_dongles(dongles, n);
	kill_7_billion_coders(coders);
	kill_7_billion_data(data);
}
