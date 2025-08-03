/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   timer.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 16:18:03 by manter            #+#    #+#             */
/*   Updated: 2025/08/03 14:37:22 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	chek_done(t_data *data)
{
	int	value;

	pthread_mutex_lock(&data->done_lock);
	value = data->done;
	pthread_mutex_unlock(&data->done_lock);
	return (value);
}

void	clean_up(t_data *data)
{
	int	i;

	pthread_mutex_destroy(&data->print_lock);
	pthread_mutex_destroy(&data->done_lock);
	if (data->philosophers)
	{
		i = 0;
		while (i < data->nbr_philosophers)
		{
			pthread_mutex_destroy(&data->philosophers[i].last_meal_lock);
			i++;
		}
		free(data->philosophers);
	}
	if (data->forks)
	{
		i = 0;
		while (i < data->nbr_philosophers)
		{
			pthread_mutex_destroy(&data->forks[i]);
			i++;
		}
		free(data->forks);
	}
}

long	ft_time(void)
{
	struct timeval	tv;

	if (gettimeofday(&tv, NULL) == -1)
		return (write(2, "failed to get the time in ms!!", 30), 0);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

void	chill_down(long time_to_do, t_data *data)
{
	long	beginning_time;

	beginning_time = ft_time();
	while ((ft_time() - beginning_time) < time_to_do)
	{
		if (chek_done(data))
			break ;
		usleep(200);
	}
}
