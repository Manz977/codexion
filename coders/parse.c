/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 13:37:27 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/17 13:37:27 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static int	is_valid_number(const char *str, long *out)
{
	int		i;
	long	value;

	if (strlen(str) == 0)
		return (-1);
	i = 0;
	value = 0;
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (-1);
		value = value * 10 + (str[i] - '0');
		if (value > INT_MAX)
			return (-1);
		i++;
	}
	if (value == 0)
		return (-1);
	*out = value;
	return (0);
}

static int	parse_scheduler(const char *str, t_sim *sim)
{
	if (strcmp(str, "fifo") == 0)
	{
		sim->scheduler = FIFO;
		return (0);
	}
	if (strcmp(str, "edf") == 0)
	{
		sim->scheduler = EDF;
		return (0);
	}
	return (-1);
}

static void	assign_values(long *values, t_sim *sim)
{
	sim->n_coders = (int)values[0];
	sim->time_to_burnout = values[1];
	sim->time_to_compile = values[2];
	sim->time_to_debug = values[3];
	sim->time_to_refactor = values[4];
	sim->compiles_required = (int)values[5];
	sim->dongle_cooldown = values[6];
}

int	parse_args(int argc, char **argv, t_sim *sim)
{
	long	values[7];
	int		i;

	if (argc != 9)
	{
		fprintf(stderr, "Error: expected 8 arguments\n");
		return (-1);
	}
	i = 0;
	while (i < 7)
	{
		if (is_valid_number(argv[i + 1], &values[i]) == -1)
		{
			fprintf(stderr, "Error: invalid numeric argument\n");
			return (-1);
		}
		i++;
	}
	if (parse_scheduler(argv[8], sim) == -1)
	{
		fprintf(stderr, "Error: scheduler must be fifo or edf\n");
		return (-1);
	}
	assign_values(values, sim);
	return (0);
}
