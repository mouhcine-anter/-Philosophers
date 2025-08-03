/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/28 11:36:12 by manter            #+#    #+#             */
/*   Updated: 2025/08/03 14:36:40 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

int	ft_protect(t_data *data)
{
	if (data->nbr_philosophers == 0 || data->nbr_must_eat == 0
		|| data->nbr_philosophers > 200)
		return (0);
	else if (data->time_to_die == 0 || data->time_to_die < 60)
		return (0);
	else if (data->time_to_eat == 0 || data->time_to_eat < 60)
		return (0);
	else if (data->time_to_sleep == 0 || data->time_to_sleep < 60)
		return (0);
	return (1);
}

int	main(int ac, char **av)
{
	t_data		data;
	pthread_t	monitor;
	int			i;
	int			var;

	var = ft_parsing(ac, av, &data);
	if (var == 2)
		return (write(2, "error in the threads part retry !!", 3));
	else if (var == 0)
		return (write(2, "error in the threads part retry !!", 35),
			clean_up(&data), 1);
	if (!ft_threads(&data, &monitor))
		return (write(2, "error in the threads part retry !!", 35),
			clean_up(&data), 1);
	i = 0;
	while (i < data.nbr_philosophers)
	{
		if (pthread_join(data.philosophers[i].thread_id, NULL) != 0)
			return (write(2, "Error: pthread_detach failed\n", 30), 1);
		i++;
	}
	pthread_join(monitor, NULL);
	clean_up(&data);
	return (0);
}
