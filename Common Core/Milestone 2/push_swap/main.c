/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 09:56:52 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/11 09:56:55 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "push_swap.h"

void	the_actual_func(int ar_size, char **argv)
{
	t_stack	a;
	t_stack	b;
	int		i;

	a.nums = malloc(sizeof(int) * ar_size);
	if (!a.nums)
		return ;
	a.size = ar_size;
	b.nums = malloc(sizeof(int) * ar_size);
	if (!b.nums)
		return (free(a.nums));
	b.size = 0;
	i = 0;
	while (i < ar_size)
	{
		a.nums[i] = atoi(argv[i + 1]);
		i++;
	}
	the_sort_tm(&a, &b);
	free(a.nums);
	free(b.nums);
}

int	main(int argc, char **argv)
{
	int	ar_size;

	if (argc <= 1)
		return (0);
	if (!checkeroni(argv))
		write(2, "Error\n", 6);
	else
	{
		if (!check_atoi(argv))
		{
			write(2, "Error\n", 6);
			return (0);
		}
		ar_size = argc - 1;
		the_actual_func(ar_size, argv);
	}
	return (0);
}
