/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 16:33:41 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/23 11:53:09 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H
# define HEAP_CAP 2
# include <stdio.h>
# include <unistd.h>
# include <stdlib.h>
# include <pthread.h>
# include <string.h>
# include <time.h>
# include <sys/time.h>
# include <limits.h>

typedef struct s_coder	t_coder;

typedef struct s_req
{
	t_coder	*coder;
	long	key;
}	t_req;

typedef struct s_data
{
	pthread_mutex_t	start_mutex;
	pthread_cond_t	start_cond;
	pthread_mutex_t	stop_mutex;
	pthread_mutex_t	print;
	int				started;
	long			start_time;
	int				stop;
	int				n;
	long			req_id;
	pthread_mutex_t	req_mutex;
}	t_data;

typedef struct s_dongle
{
	pthread_mutex_t	mutex;
	pthread_cond_t	cond;
	t_data			*data;
	int				id;
	int				taken;
	int				dongle_cooldown;
	long			av_at;
	t_req			queue[HEAP_CAP];
	int				q_size;
}	t_dongle;

struct s_coder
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
	long			last_compile_start;
	int				scheduler;
	pthread_mutex_t	compile_mutex;
};

typedef struct s_monitor
{
	pthread_t		monitor;
	t_coder			*coders;
	t_dongle		*dongles;
	t_data			*data;
	int				n;
}	t_monitor;

long		now_ms(void);
void		ms_sleep(long ms, t_data *data);
void		sleep_until(long target, t_data *data);
int			stopped(t_data *data);
void		wait_for_start(t_data *data);
void		start_it_up(t_data *data, t_coder *coders, int n);
int			generate_data(t_data *data, int n);
t_dongle	*create_dongles(char **argv, t_data *data);
t_coder		*create_coders(char **argv, t_dongle *dongles, t_data *data);
int			create_monitor(t_monitor *monitor, t_coder *coders,
				t_dongle *dongles, t_data *data);
int			start_coders(t_coder *coders, int n, int *created);
void		join_c(t_coder *coders, int n);
int			start_the_shi(char **argv);
void		set_stop(t_data *data);
void		kill_7_billion_dongles(t_dongle *dongles, int n);
void		kill_7_billion_coders(t_coder *coders, int n);
void		kill_data(t_data *data);
void		kill_them_all(t_coder *coders, t_dongle *dongles,
				t_data *data);
void		*dongling(void *arg);
void		print_msg(char *msg, t_coder *coder);
void		wake_all_dongles(t_dongle *dongles, int n);
void		*monitoring(void *arg);

void		push_request(t_coder *coder, t_dongle *dongle, long key);
void		pop_req(t_dongle *dongle);
int			top(t_coder *c, t_dongle *dongle);
int			is_lower(t_req a, t_req b);
long		make_key(t_coder *coder);
int			can_go(t_coder *coder);

#endif
