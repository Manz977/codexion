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

static void	print_parsed(t_sim *sim)
{
	printf("coders=%d burnout=%ld compile=%ld\n",
		sim->n_coders, sim->time_to_burnout, sim->time_to_compile);
	printf("debug=%ld refactor=%ld required=%d\n",
		sim->time_to_debug, sim->time_to_refactor,
		sim->compiles_required);
	printf("cooldown=%ld scheduler=%d\n",
		sim->dongle_cooldown, sim->scheduler);
}

int	main(int argc, char **argv)
{
	t_sim	sim;

	memset(&sim, 0, sizeof(sim));
	if (parse_args(argc, argv, &sim) == -1)
		return (1);
	print_parsed(&sim);
	return (0);
}
