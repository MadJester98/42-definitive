/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ordering.c                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: aldel-lu <aldel-lu@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/19 12:02:09 by aldel-lu          #+#    #+#             */
/*   Updated: 2026/12/19 12:04:49 by aldel-lu         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

int	top(t_coder *c, t_dongle *d)
{
	if (d->q_size <= 0)
		return (0);
	return (d->queue[0].coder->id == c->id);
}

int	is_lower(t_req a, t_req b)
{
	if (a.key < b.key)
		return (1);
	if (a.key == b.key)
		return (a.coder->id < b.coder->id);
	return (0);
}
