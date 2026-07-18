/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	build_timeout(long target_ms, struct timespec *ts)
{
	ts->tv_sec = target_ms / 1000;
	ts->tv_nsec = (target_ms % 1000) * 1000000;
}

static long	next_wake(t_dongle *d)
{
	long	now;
	long	wake;

	now = get_time_ms();
	wake = now + 20;
	if (!d->held && d->free_at_ms > now && d->free_at_ms < wake)
		wake = d->free_at_ms;
	return (wake);
}

static int	can_take(t_dongle *d, int coder_id)
{
	if (d->held || get_time_ms() < d->free_at_ms)
		return (0);
	return (heap_min_id(&d->waiters) == coder_id);
}

int	dongle_take(t_dongle *d, t_sim *sim, t_coder *coder)
{
	struct timespec	ts;
	long			key;

	pthread_mutex_lock(&d->lock);
	key = scheduler_key(sim, coder, d);
	heap_push(&d->waiters, coder->id, key);
	while (!sim_is_over(sim) && !can_take(d, coder->id))
	{
		build_timeout(next_wake(d), &ts);
		pthread_cond_timedwait(&d->cond, &d->lock, &ts);
	}
	heap_remove(&d->waiters, coder->id);
	if (sim_is_over(sim))
	{
		pthread_mutex_unlock(&d->lock);
		return (0);
	}
	d->held = 1;
	pthread_mutex_unlock(&d->lock);
	log_action(sim, coder->id, "has taken a dongle");
	return (1);
}

void	dongle_release(t_dongle *d, long cooldown)
{
	pthread_mutex_lock(&d->lock);
	d->held = 0;
	d->free_at_ms = get_time_ms() + cooldown;
	pthread_cond_broadcast(&d->cond);
	pthread_mutex_unlock(&d->lock);
}
