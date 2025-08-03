/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parcing.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 11:45:13 by manter            #+#    #+#             */
/*   Updated: 2025/08/03 14:41:10 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

static int	ft_data_philo(t_data *data)
{
	int		i;

	data->philosophers = malloc(sizeof(t_philo) * data->nbr_philosophers);
	if (!data->philosophers)
		return (write(2, "parsing error retry !!", 22), 0);
	i = 0;
	while (i < data->nbr_philosophers)
	{
		data->philosophers[i].id = i + 1;
		data->philosophers[i].count_meal_eaten = 0;
		data->philosophers[i].last_meal_time = data->beginning;
		data->philosophers[i].right_fork = &data->forks[i];
		data->philosophers[i].left_fork
			= &data->forks[(i + 1) % data->nbr_philosophers];
		data->philosophers[i].data = data;
		if (pthread_mutex_init(
				&data->philosophers[i].last_meal_lock, NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&data->philosophers[i].last_meal_lock);
			return (free(data->philosophers), write(2, "error", 5), 0);
		}
		i++;
	}
	return (1);
}

static int	ft_data_mutex_forkes(t_data *data)
{
	int		i;

	data->forks = malloc(sizeof(pthread_mutex_t) * data->nbr_philosophers);
	if (!data->forks)
		return (write(2, "parsing error retry !!", 22), 0);
	i = 0;
	while (i < data->nbr_philosophers)
	{
		if (pthread_mutex_init(&data->forks[i], NULL) != 0)
		{
			while (--i >= 0)
				pthread_mutex_destroy(&data->forks[i]);
			free(data->forks);
			return (write(2, "parsing error retry !!", 22), 0);
		}
		i++;
	}
	return (1);
}

static int	ft_data_mutex(t_data *data)
{
	if (pthread_mutex_init(&data->print_lock, NULL) != 0)
		return (write(2, "parsing error retry !!", 22), 0);
	if (pthread_mutex_init(&data->done_lock, NULL) != 0)
	{
		pthread_mutex_destroy(&data->print_lock);
		return (write(2, "parsing error retry !!", 22), 0);
	}
	if (!ft_data_mutex_forkes(data))
	{
		pthread_mutex_destroy(&data->print_lock);
		pthread_mutex_destroy(&data->done_lock);
		return (0);
	}
	return (1);
}

static void	ft_data(t_data *data, int ac, char **av)
{
	data->nbr_philosophers = ft_atoi(av[1]);
	data->time_to_die = ft_atoi(av[2]);
	data->time_to_eat = ft_atoi(av[3]);
	data->time_to_sleep = ft_atoi(av[4]);
	if (ac == 6)
		data->nbr_must_eat = ft_atoi(av[5]);
	else
		data->nbr_must_eat = -1;
	data->done = 0;
	data->forks = NULL;
	data->philosophers = NULL;
}

int	ft_parsing(int ac, char **av, t_data *data)
{
	if (!ft_chek(ac, av))
		return (2);
	ft_data(data, ac, av);
	if (ft_protect(data) == 0)
		return (2);
	if (!ft_data_mutex(data))
		return (0);
	data->beginning = ft_time();
	if (!ft_data_philo(data))
		return (0);
	return (1);
}
