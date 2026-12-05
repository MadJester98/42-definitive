/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   push_swap.h                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/03/11 09:58:08 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/03/11 09:58:10 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PUSH_SWAP_H
# define PUSH_SWAP_H

# include <stdlib.h>
# include <string.h>
# include <stdio.h>
# include <limits.h>
# include <unistd.h>
# include <bsd/string.h>
# include <time.h>

typedef struct stack
{
	int	*nums;
	int	size;
}	t_stack;

void	swap(t_stack *stk);
void	push(t_stack *stk1, t_stack *stk2);
void	rotate(t_stack *stk);
void	rrotate(t_stack *stk);

void	sa(t_stack *a);
void	sb(t_stack *b);
void	ss(t_stack *a, t_stack *b);
void	pa(t_stack *b, t_stack *a);
void	pb(t_stack *a, t_stack *b);
void	ra(t_stack *a);
void	rb(t_stack *b);
void	rr(t_stack *a, t_stack *b);
void	rra(t_stack *a);
void	rrb(t_stack *b);
void	rrr(t_stack *a, t_stack *b);

int		check_num(char *elem);
int		checkeroni(char **input);
int		check_atoi(char **argv);
int		check_atoi_limits(char *str);
int		check_sort(t_stack *a, t_stack *b);

long	ft_atoi(const char *str);
int		ft_strcmp(char *s1, char *s2);
int		ft_isdigit(int c);

void	the_actual_func(int ar_size, char **argv);
void	the_sort_tm(t_stack *a, t_stack *b);
void	turk_sort(t_stack *a, t_stack *b);
void	sorthree(t_stack *stk);
void	sortfour(t_stack *a, t_stack *b);
void	barrel_rot(t_stack *a, t_stack *b, int a_index, int b_index);

int		get_max(t_stack *stk);
int		get_min(t_stack *stk);
int		get_index(t_stack *stk, int elem);
int		cheap_index(t_stack *a, t_stack *b);
int		b_interval(int elem, t_stack *b);

int		calc_cost(t_stack *a, t_stack *b, int a_index);
int		calc_cost_sum(int count_a, int count_b, int flag);

void	choose_rotate_min_a(t_stack *stk);
void	choose_rotate_a(t_stack *stk, int elem);
int		fits_between_a(int prev, int next, int elem);

void	same_rot(t_stack *a, t_stack *b, int a_index, int b_index);
void	same_rev_rot(t_stack *a, t_stack *b, int a_index, int b_index);
void	diff_rot(t_stack *a, t_stack *b, int a_index, int b_index);

#endif
