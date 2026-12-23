/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:28:45 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/21 17:04:16 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_number(char *str)
{
	int	i;

	i = 0;
	if (str[0] == 0)
		return (0);
	while (str[i])
	{
		if (str[i] < 48 || str[i] > 57)
			return (0);
		i++;
	}
	return (1);
}

static int	checks(char **argv)
{
	int	i;

	i = 2;
	if (!is_number(argv[1]) || atoi(argv[1]) <= 0)
		return (fprintf(stderr, "There must be at least 1 actual coder\n"));
	while (i <= 7)
	{
		if (!is_number(argv[i]) || atoi(argv[i]) < 0)
			return (fprintf(stderr, "Input actual numbers please\n"));
		i++;
	}
	if (strcmp(argv[8], "edf") && strcmp(argv[8], "fifo"))
		return (printf("Scheduler must be 'fifo' or 'edf'\n"));
	return (0);
}

int	main(int argc, char **argv)
{
	int	check;

	if (argc != 9)
	{
		fprintf(stderr, "Not the correct number of arguments. "
			"Must give 8 arguments:\nnumber_of_coders\ntime_to_burnout\n"
			"time_to_compile\ntime_to_debug\ntime_to_refactor\n"
			"number_of_compiles_required\ndongle_cooldown\nscheduler\n");
		return (1);
	}
	check = checks(argv);
	if (check)
		return (1);
	return (start_the_shi(argv));
}
