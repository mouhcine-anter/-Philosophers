/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   threads_utilities.c                                :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: manter <manter@student.42.fr>              +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2025/07/29 11:01:40 by manter            #+#    #+#             */
/*   Updated: 2025/08/03 13:59:39 by manter           ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "philo.h"

void	put_forks(t_philo *philo)
{
	pthread_mutex_unlock(philo->right_fork);
	pthread_mutex_unlock(philo->left_fork);
}

void	get_forks(t_philo *philo)
{
	pthread_mutex_lock(philo->right_fork);
	to_do(philo, "has taken a fork");
	pthread_mutex_lock(philo->left_fork);
	to_do(philo, "has taken a fork");
}

void	ft_feed(t_philo *philo)
{
	if (chek_done(philo->data))
		return ;
	get_forks(philo);
	to_do(philo, "is eating");
	pthread_mutex_lock(&philo->last_meal_lock);
	philo->last_meal_time = ft_time();
	pthread_mutex_unlock(&philo->last_meal_lock);
	chill_down(philo->data->time_to_eat, philo->data);
	pthread_mutex_lock(&philo->last_meal_lock);
	philo->count_meal_eaten++;
	pthread_mutex_unlock(&philo->last_meal_lock);
	put_forks(philo);
}

void	ft_sleep(t_philo *philo)
{
	if (chek_done(philo->data))
		return ;
	to_do(philo, "is sleeping");
	chill_down(philo->data->time_to_sleep, philo->data);
}

void	ft_think(t_philo *philo)
{
	if (chek_done(philo->data))
		return ;
	to_do(philo, "is thinking");
}
