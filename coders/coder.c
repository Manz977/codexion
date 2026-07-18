/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   coder.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	acquire_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	first = coder->left;
	second = coder->right;
	if (second->id < first->id)
	{
		first = coder->right;
		second = coder->left;
	}
	if (!dongle_take(first, coder->sim, coder))
		return (0);
	if (!dongle_take(second, coder->sim, coder))
	{
		dongle_release(first, coder->sim->dongle_cooldown);
		return (0);
	}
	return (1);
}

static void	release_dongles(t_coder *coder)
{
	dongle_release(coder->left, coder->sim->dongle_cooldown);
	dongle_release(coder->right, coder->sim->dongle_cooldown);
}

static void	run_phase(t_sim *sim, int id, const char *msg, long ms)
{
	log_action(sim, id, msg);
	precise_sleep(sim, ms);
}

static void	run_cycle(t_coder *coder)
{
	t_sim	*sim;

	sim = coder->sim;
	if (!acquire_dongles(coder))
		return ;
	pthread_mutex_lock(&coder->state_lock);
	coder->last_compile_start = get_time_ms();
	pthread_mutex_unlock(&coder->state_lock);
	run_phase(sim, coder->id, "is compiling", sim->time_to_compile);
	release_dongles(coder);
	pthread_mutex_lock(&coder->state_lock);
	coder->compile_count++;
	pthread_mutex_unlock(&coder->state_lock);
	run_phase(sim, coder->id, "is debugging", sim->time_to_debug);
	run_phase(sim, coder->id, "is refactoring", sim->time_to_refactor);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->id % 2 == 0)
	{
		precise_sleep(coder->sim, coder->sim->time_to_compile / 2);
		pthread_mutex_lock(&coder->state_lock);
		coder->last_compile_start = get_time_ms();
		pthread_mutex_unlock(&coder->state_lock);
	}
	if (coder->left == coder->right)
	{
		if (dongle_take(coder->left, coder->sim, coder))
		{
			while (!sim_is_over(coder->sim))
				precise_sleep(coder->sim, 50);
			dongle_release(coder->left, coder->sim->dongle_cooldown);
		}
		return (NULL);
	}
	while (!sim_is_over(coder->sim))
		run_cycle(coder);
	return (NULL);
}
