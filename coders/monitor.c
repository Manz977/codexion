/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static long	time_since_compile(t_coder *coder)
{
	long	start;

	pthread_mutex_lock(&coder->state_lock);
	start = coder->last_compile_start;
	pthread_mutex_unlock(&coder->state_lock);
	return (get_time_ms() - start);
}

static int	check_burnout(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->n_coders)
	{
		if (time_since_compile(&sim->coders[i]) > sim->time_to_burnout)
		{
			log_burnout(sim, sim->coders[i].id);
			return (1);
		}
		i++;
	}
	return (0);
}

static int	check_success(t_sim *sim)
{
	int	i;
	int	count;

	i = 0;
	while (i < sim->n_coders)
	{
		pthread_mutex_lock(&sim->coders[i].state_lock);
		count = sim->coders[i].compile_count;
		pthread_mutex_unlock(&sim->coders[i].state_lock);
		if (count < sim->compiles_required)
			return (0);
		i++;
	}
	return (1);
}

void	*monitor_routine(void *arg)
{
	t_sim	*sim;

	sim = (t_sim *)arg;
	while (!sim_is_over(sim))
	{
		if (check_burnout(sim))
			return (NULL);
		if (check_success(sim))
		{
			pthread_mutex_lock(&sim->stop_lock);
			sim->stop = 1;
			pthread_mutex_unlock(&sim->stop_lock);
			return (NULL);
		}
		usleep(2000);
	}
	return (NULL);
}
