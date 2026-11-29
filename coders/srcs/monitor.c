/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   monitor.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:33:00 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:33:00 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

static int	check_burnout(t_data *data)
{
	int		i;
	long	now;
	long	deadline;

	i = 0;
	now = get_time_ms();
	while (i < data->nb_coders)
	{
		pthread_mutex_lock(&data->coders[i].lock);
		deadline = data->coders[i].last_compile_time
			+ data->time_to_burnout;
		pthread_mutex_unlock(&data->coders[i].lock);
		if (now >= deadline)
		{
			print_action(data, data->coders[i].id, "burned out");
			return (1);
		}
		i++;
	}
	return (0);
}

static int	check_all_finished(t_data *data)
{
	int	i;
	int	done;

	if (data->nb_compiles_req == 0)
		return (0);
	i = 0;
	done = 0;
	while (i < data->nb_coders)
	{
		pthread_mutex_lock(&data->coders[i].lock);
		if (data->coders[i].compiles_done >= data->nb_compiles_req)
			done++;
		pthread_mutex_unlock(&data->coders[i].lock);
		i++;
	}
	return (done == data->nb_coders);
}

static void	wake_all_dongles(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_coders)
	{
		pthread_mutex_lock(&data->dongles[i].mutex);
		pthread_cond_broadcast(&data->dongles[i].cond);
		pthread_mutex_unlock(&data->dongles[i].mutex);
		i++;
	}
}

void	*monitor_routine(void *arg)
{
	t_data	*data;

	data = (t_data *)arg;
	while (is_sim_running(data))
	{
		if (check_burnout(data) || check_all_finished(data))
		{
			stop_simulation(data);
			wake_all_dongles(data);
			return (NULL);
		}
		usleep(1000);
	}
	return (NULL);
}
