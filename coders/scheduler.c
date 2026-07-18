/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   scheduler.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	scheduler_key(t_sim *sim, t_coder *coder, t_dongle *dongle)
{
	long	key;

	if (sim->scheduler == FIFO)
	{
		key = dongle->next_seq;
		dongle->next_seq++;
		return (key);
	}
	pthread_mutex_lock(&coder->state_lock);
	key = coder->last_compile_start + sim->time_to_burnout;
	pthread_mutex_unlock(&coder->state_lock);
	return (key);
}
