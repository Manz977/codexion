/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	destroy_dongle(t_dongle *dongle)
{
	pthread_cond_destroy(&dongle->cond);
	pthread_mutex_destroy(&dongle->lock);
	free(dongle->waiters.nodes);
}

void	destroy_dongles(t_dongle *dongles, int count)
{
	int	i;

	if (!dongles)
		return ;
	i = 0;
	while (i < count)
	{
		destroy_dongle(&dongles[i]);
		i++;
	}
	free(dongles);
}

static void	destroy_coder(t_coder *coder)
{
	pthread_mutex_destroy(&coder->state_lock);
}

void	destroy_coders(t_coder *coders, int count)
{
	int	i;

	if (!coders)
		return ;
	i = 0;
	while (i < count)
	{
		destroy_coder(&coders[i]);
		i++;
	}
	free(coders);
}

void	cleanup_sim(t_sim *sim)
{
	destroy_coders(sim->coders, sim->n_coders);
	destroy_dongles(sim->dongles, sim->n_coders);
	pthread_mutex_destroy(&sim->print_lock);
	pthread_mutex_destroy(&sim->stop_lock);
}
