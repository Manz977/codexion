/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   codexion.h                                         :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/17 13:38:27 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/17 13:38:27 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef CODEXION_H
# define CODEXION_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <string.h>
# include <sys/time.h>
# include <unistd.h>
# include <limits.h>

typedef enum e_sched
{
	FIFO,
	EDF
}	t_sched;

typedef struct s_heap_node
{
	int		coder_id;
	long	key;
}	t_heap_node;

typedef struct s_heap
{
	t_heap_node	*nodes;
	int			size;
	int			capacity;
}	t_heap;

typedef struct s_dongle
{
	int				id;
	pthread_mutex_t	lock;
	pthread_cond_t	cond;
	int				held;
	long			free_at_ms;
	long			next_seq;
	t_heap			waiters;
}	t_dongle;

typedef struct s_coder
{
	int				id;
	pthread_t		thread;
	pthread_mutex_t	state_lock;
	long			last_compile_start;
	int				compile_count;
	t_dongle		*left;
	t_dongle		*right;
	struct s_sim	*sim;
}	t_coder;

typedef struct s_sim
{
	int				n_coders;
	long			time_to_burnout;
	long			time_to_compile;
	long			time_to_debug;
	long			time_to_refactor;
	int				compiles_required;
	long			dongle_cooldown;
	t_sched			scheduler;
	long			start_time;
	t_dongle		*dongles;
	t_coder			*coders;
	pthread_t		monitor;
	int				stop;
	pthread_mutex_t	stop_lock;
	pthread_mutex_t	print_lock;
}	t_sim;

int	parse_args(int argc, char **argv, t_sim *sim);

#endif
