/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return (tv.tv_sec * 1000 + tv.tv_usec / 1000);
}

int	sim_is_over(t_sim *sim)
{
	int	over;

	pthread_mutex_lock(&sim->stop_lock);
	over = sim->stop;
	pthread_mutex_unlock(&sim->stop_lock);
	return (over);
}

void	precise_sleep(t_sim *sim, long ms)
{
	long	target;

	target = get_time_ms() + ms;
	while (get_time_ms() < target && !sim_is_over(sim))
		usleep(300);
}
