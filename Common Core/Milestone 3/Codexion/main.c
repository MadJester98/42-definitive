/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/06 10:28:45 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/02 11:04:57 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	main(int argc, char **argv)
{
	int	i;

	i = 1;
	if (argc != 9)
	{
		printf("Not the correct number of arguments. ");
		printf("Must give 'number_of_coders time_to_burnout time_to_compile ");
		printf("time_to_debug time_to_refactor number_of_compiles_required ");
		printf("dongle_cooldown scheduler'\n");
		return (0);
	}
	while (i <= 7)
	{
		if ((atoi(argv[i]) <= 0) && strcmp(argv[i], "0"))
			return (printf("Input actual numbers please %d\n", i));
		i++;
	}
	if (strcmp(argv[8], "edf") && strcmp(argv[8], "fifo"))
		return (printf("Scheduler must be 'fifo' or 'edf'\n"));
	start_the_shi(argv);
	return (0);
}
