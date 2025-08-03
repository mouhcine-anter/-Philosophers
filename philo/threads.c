/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 08:01:18 by manter            #+#    #+#             */
/*   Updated: 2025/08/03 13:11:05 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	single_philo_chek(t_philo *philo)
{
	if (philo->data->nbr_philosophers == 1)
	{
		to_do(philo, "has taken a fork");
		chill_down(philo->data->time_to_die, philo->data);
		return (1);
	}
	return (0);
}

void	to_do(t_philo *philo, char *str)
{
	long	temp;
	int		value;

	if (chek_done(philo->data))
		return ;
	pthread_mutex_lock(&philo->data->print_lock);
	if (str[0] != 'd')
	{
		temp = ft_time() - philo->data->beginning;
		pthread_mutex_lock(&philo->data->done_lock);
		value = philo->data->done;
		pthread_mutex_unlock(&philo->data->done_lock);
		if (value)
		{
			pthread_mutex_unlock(&philo->data->print_lock);
			return ;
		}
		printf("%ld %ld %s\n", temp, philo->id, str);
	}
	pthread_mutex_unlock(&philo->data->print_lock);
}

int	chek_philo_dead(t_data *data, int i)
{
	long	time_diff;
	long	temp;

	pthread_mutex_lock(&data->philosophers[i].last_meal_lock);
	time_diff = ft_time() - data->philosophers[i].last_meal_time;
	pthread_mutex_unlock(&data->philosophers[i].last_meal_lock);
	if (time_diff > data->time_to_die)
	{
		pthread_mutex_lock(&data->done_lock);
		data->done = 1;
		pthread_mutex_unlock(&data->done_lock);
		temp = ft_time() - data->beginning;
		pthread_mutex_lock(&data->print_lock);
		printf("%ld %ld %s\n", temp, data->philosophers[i].id, "died");
		pthread_mutex_unlock(&data->print_lock);
		return (1);
	}
	return (0);
}

int	philos_full(t_data *data)
{
	int	i;

	if (data->nbr_must_eat == -1)
		return (0);
	i = 0;
	while (i < data->nbr_philosophers)
	{
		pthread_mutex_lock(&data->philosophers[i].last_meal_lock);
		if (data->philosophers[i].count_meal_eaten < data->nbr_must_eat)
		{
			pthread_mutex_unlock(&data->philosophers[i].last_meal_lock);
			return (0);
		}
		pthread_mutex_unlock(&data->philosophers[i].last_meal_lock);
		i++;
	}
	return (1);
}
