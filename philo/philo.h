/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   philo.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 11:45:59 by manter            #+#    #+#             */
/*   Updated: 2025/07/31 12:46:52 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef PHILO_H
# define PHILO_H

# include <pthread.h>
# include <stdio.h>
# include <stdlib.h>
# include <sys/time.h>
# include <unistd.h>
# include <limits.h>

typedef struct s_philo	t_philo;

typedef struct s_data
{
	long			nbr_philosophers;
	long			beginning;
	long			time_to_die;
	long			time_to_sleep;
	long			time_to_eat;
	long			nbr_must_eat;
	long			done;
	pthread_mutex_t	*forks;
	pthread_mutex_t	print_lock;
	pthread_mutex_t	done_lock;
	t_philo			*philosophers;
}					t_data;

typedef struct s_philo
{
	long			id;
	pthread_t		thread_id;
	long			last_meal_time;
	long			count_meal_eaten;
	pthread_mutex_t	*left_fork;
	pthread_mutex_t	*right_fork;
	pthread_mutex_t	last_meal_lock;
	t_data			*data;
}					t_philo;

int		ft_parsing(int ac, char **av, t_data *data);
int		ft_chek(int ac, char **av);
long	ft_atoi(const char *str);
long	ft_time(void);
void	clean_up(t_data *data);
int		chek_done(t_data *data);
void	to_do(t_philo *philo, char *str);
void	chill_down(long time_to_do, t_data *data);
int		ft_threads(t_data *data, pthread_t *monitor);
void	*to_do_monitor(void *arg);
void	ft_think(t_philo *philo);
void	ft_sleep(t_philo *philo);
void	ft_feed(t_philo *philo);
int		chek_philo_dead(t_data *data, int i);
int		philos_full(t_data *data);
void	*philo_traject(void *arg);
int		single_philo_chek(t_philo *philo);
int		ft_protect(t_data *data);

#endif