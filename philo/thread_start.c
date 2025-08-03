/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   thread_start.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 12:02:00 by manter            #+#    #+#             */
/*   Updated: 2025/08/03 14:17:30 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	*philo_traject(void *arg)
{
	t_philo	*philo;
	t_data	*data;

	philo = (t_philo *)arg;
	data = philo->data;
	if (single_philo_chek(philo) == 1)
		return (NULL);
	if (philo->id % 2 == 0)
		usleep(200);
	while (!chek_done(data))
	{
		ft_feed(philo);
		ft_sleep(philo);
		ft_think(philo);
	}
	return (NULL);
}

void	*to_do_monitor(void *arg)
{
	t_data	*data;
	int		i;

	data = (t_data *)arg;
	while (1)
	{
		i = 0;
		while (i < data->nbr_philosophers)
		{
			if (chek_philo_dead(data, i))
				return (NULL);
			i++;
		}
		if (philos_full(data))
		{
			pthread_mutex_lock(&data->done_lock);
			data->done = 1;
			pthread_mutex_unlock(&data->done_lock);
			return (NULL);
		}
	}
	return (NULL);
}

int	philo_treades(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nbr_philosophers)
	{
		if (pthread_create(
				&data->philosophers[i].thread_id, NULL,
				philo_traject, &data->philosophers[i]) != 0)
		{
			while (--i >= 0)
				if (pthread_join(data->philosophers[i].thread_id, NULL))
					return (write(2, "Error: pthread_detach failed\n", 30), 0);
			return (0);
		}
		i++;
	}
	return (1);
}

int	ft_threads(t_data *data, pthread_t *monitor)
{
	int	i;

	i = 0;
	if (!philo_treades(data))
		return (0);
	if (pthread_create(monitor, NULL, to_do_monitor, data) != 0)
	{
		while (i < data->nbr_philosophers)
			if (pthread_join(data->philosophers[i++].thread_id, NULL) != 0)
				return (write(2, "Error: pthread_detach failed\n", 30), 0);
		return (0);
	}
	return (1);
}
