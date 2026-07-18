/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	init_dongle(t_dongle *dongle, int id, int n_coders)
{
	dongle->id = id;
	dongle->held = 0;
	dongle->free_at_ms = 0;
	dongle->next_seq = 0;
	dongle->waiters.size = 0;
	dongle->waiters.capacity = n_coders;
	dongle->waiters.nodes = malloc(sizeof(t_heap_node) * n_coders);
	if (!dongle->waiters.nodes)
		return (-1);
	if (pthread_mutex_init(&dongle->lock, NULL) != 0)
	{
		free(dongle->waiters.nodes);
		return (-1);
	}
	if (pthread_cond_init(&dongle->cond, NULL) != 0)
	{
		pthread_mutex_destroy(&dongle->lock);
		free(dongle->waiters.nodes);
		return (-1);
	}
	return (0);
}

static int	init_dongles(t_sim *sim)
{
	int	i;

	sim->dongles = malloc(sizeof(t_dongle) * sim->n_coders);
	if (!sim->dongles)
		return (-1);
	i = 0;
	while (i < sim->n_coders)
	{
		if (init_dongle(&sim->dongles[i], i + 1, sim->n_coders) == -1)
		{
			destroy_dongles(sim->dongles, i);
			sim->dongles = NULL;
			return (-1);
		}
		i++;
	}
	return (0);
}

static int	init_coder(t_coder *coder, int id, t_sim *sim)
{
	int	n;

	n = sim->n_coders;
	coder->id = id;
	coder->last_compile_start = sim->start_time;
	coder->compile_count = 0;
	coder->sim = sim;
	coder->right = &sim->dongles[id - 1];
	coder->left = &sim->dongles[(id - 2 + n) % n];
	if (pthread_mutex_init(&coder->state_lock, NULL) != 0)
		return (-1);
	return (0);
}

static int	init_coders(t_sim *sim)
{
	int	i;

	sim->coders = malloc(sizeof(t_coder) * sim->n_coders);
	if (!sim->coders)
		return (-1);
	i = 0;
	while (i < sim->n_coders)
	{
		if (init_coder(&sim->coders[i], i + 1, sim) == -1)
		{
			destroy_coders(sim->coders, i);
			sim->coders = NULL;
			return (-1);
		}
		i++;
	}
	return (0);
}

int	init_sim(t_sim *sim)
{
	if (pthread_mutex_init(&sim->stop_lock, NULL) != 0)
		return (-1);
	if (pthread_mutex_init(&sim->print_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&sim->stop_lock);
		return (-1);
	}
	sim->stop = 0;
	sim->start_time = get_time_ms();
	if (init_dongles(sim) == -1)
	{
		cleanup_sim(sim);
		return (-1);
	}
	if (init_coders(sim) == -1)
	{
		cleanup_sim(sim);
		return (-1);
	}
	return (0);
}
