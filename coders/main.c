/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 13:38:27 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/17 13:38:27 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	spawn_coders(t_sim *sim)
{
	int	i;

	i = 0;
	while (i < sim->n_coders)
	{
		if (pthread_create(&sim->coders[i].thread, NULL,
				coder_routine, &sim->coders[i]) != 0)
			return (i);
		i++;
	}
	return (i);
}

static void	join_coders(t_sim *sim, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(sim->coders[i].thread, NULL);
		i++;
	}
}

static void	abort_sim(t_sim *sim, int started)
{
	pthread_mutex_lock(&sim->stop_lock);
	sim->stop = 1;
	pthread_mutex_unlock(&sim->stop_lock);
	join_coders(sim, started);
	cleanup_sim(sim);
	fprintf(stderr, "Error: failed to start simulation threads\n");
}

int	main(int argc, char **argv)
{
	t_sim	sim;
	int		started;

	memset(&sim, 0, sizeof(sim));
	if (parse_args(argc, argv, &sim) == -1)
		return (1);
	if (init_sim(&sim) == -1)
	{
		fprintf(stderr, "Error: failed to initialize simulation\n");
		return (1);
	}
	started = spawn_coders(&sim);
	if (started < sim.n_coders
		|| pthread_create(&sim.monitor, NULL, monitor_routine, &sim) != 0)
	{
		abort_sim(&sim, started);
		return (1);
	}
	join_coders(&sim, started);
	pthread_join(sim.monitor, NULL);
	cleanup_sim(&sim);
	return (0);
}
