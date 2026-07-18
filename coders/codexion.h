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

int		parse_args(int argc, char **argv, t_sim *sim);
long	get_time_ms(void);
int		sim_is_over(t_sim *sim);
void	precise_sleep(t_sim *sim, long ms);
void	log_action(t_sim *sim, int id, const char *action);
void	log_burnout(t_sim *sim, int id);
int		init_sim(t_sim *sim);
void	cleanup_sim(t_sim *sim);
void	destroy_dongles(t_dongle *dongles, int count);
void	destroy_coders(t_coder *coders, int count);
void	*coder_routine(void *arg);
void	*monitor_routine(void *arg);
int		dongle_take(t_dongle *d, t_sim *sim, t_coder *coder);
void	dongle_release(t_dongle *d, long cooldown);
void	heap_push(t_heap *h, int coder_id, long key);
void	heap_remove(t_heap *h, int coder_id);
int		heap_min_id(t_heap *h);
long	scheduler_key(t_sim *sim, t_coder *coder, t_dongle *dongle);

#endif
