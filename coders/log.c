/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   log.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

void	log_action(t_sim *sim, int id, const char *action)
{
	long	elapsed;

	pthread_mutex_lock(&sim->print_lock);
	if (sim_is_over(sim))
	{
		pthread_mutex_unlock(&sim->print_lock);
		return ;
	}
	elapsed = get_time_ms() - sim->start_time;
	printf("%ld %d %s\n", elapsed, id, action);
	pthread_mutex_unlock(&sim->print_lock);
}

void	log_burnout(t_sim *sim, int id)
{
	long	elapsed;

	pthread_mutex_lock(&sim->print_lock);
	elapsed = get_time_ms() - sim->start_time;
	printf("%ld %d burned out\n", elapsed, id);
	pthread_mutex_lock(&sim->stop_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_lock);
	pthread_mutex_unlock(&sim->print_lock);
}
