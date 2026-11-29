/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   sim_utils.c                                        :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:33:31 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:33:31 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

int	is_sim_running(t_data *data)
{
	int	running;

	pthread_mutex_lock(&data->sim_lock);
	running = data->sim_running;
	pthread_mutex_unlock(&data->sim_lock);
	return (running);
}

void	stop_simulation(t_data *data)
{
	pthread_mutex_lock(&data->sim_lock);
	data->sim_running = 0;
	pthread_mutex_unlock(&data->sim_lock);
}
