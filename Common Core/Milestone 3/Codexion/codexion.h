/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 16:33:41 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/14 17:07:01 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <string.h>
# include <time.h>
# include <sys/time.h>

typedef struct data
{
	pthread_mutex_t	start_mutex;
	pthread_cond_t	start_cond;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print;
	int				started;
	long			start_time;
	int				stop;
	//sum other shit to add later
}	t_data;

typedef struct dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_data			*data;
	int				id;
	int				taken;
	int				dongle_cooldown;
	long			available_at;
}	t_dongle;

typedef struct coder
{
	pthread_t		coder;
	t_dongle		*l_dongle;
	t_dongle		*r_dongle;
	t_data			*data;
	int				id;
	int				time_to_burnout;
	int				time_to_compile;
	int				time_to_debug;
	int				time_to_refactor;
	int				compiles_required;
	int				compiles_done;
}	t_coder;

typedef struct monitor
{
	pthread_t		monitor;
	t_coder			**coders;
	t_dongle		**dongles;
	t_data			*data;
}	t_monitor;

// typedef struct sim
// {
// 	pthread_t		sim;
// 	t_monitor		monitor;
// 	t_coder			**coders;
// 	t_dongle		**dongles;
// }	t_sim;

// typedef struct codexion
// {
// 	pthread_t		codexion;
// }	t_codexion;

long		now_ms(void);
void		ms_sleep(long ms);
int			is_stopped(t_data *data);
void		wait_for_start(t_data *data);
int			generate_data(t_data *data);
t_dongle	*create_dongles(char **argv, int n, t_data *data);
t_coder		*create_coders(char **argv, int num, t_dongle *dongles,
				t_data *data);
void		start_coders(t_coder *coders, int n);
void		join_coders(t_coder *coders, int n);
int			start_the_shi(char **argv);
void		kill_7_billion_dongles(t_dongle *dongles, int n);
void		kill_7_billion_coders(t_coder *coders);
void		kill_7_billion_data(t_data *data);
void		kill_them_all(t_coder *coders, t_dongle *dongles,
				t_data *data, int n);
void		*dongling(void *arg);
void		print_msg(char *msg, t_coder *coder);

#endif
