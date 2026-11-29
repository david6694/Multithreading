/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   cleanup.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:32:04 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:32:04 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

void	broadcast_all_dongles(t_data *data)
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

void	join_started_threads(t_data *data, int count)
{
	int	i;

	i = 0;
	while (i < count)
	{
		pthread_join(data->coders[i].thread, NULL);
		i++;
	}
}

static void	cleanup_coders(t_data *data)
{
	int	i;

	if (!data->coders)
		return ;
	i = 0;
	while (i < data->nb_coders)
	{
		pthread_mutex_destroy(&data->coders[i].lock);
		i++;
	}
	free(data->coders);
}

static void	cleanup_dongles(t_data *data)
{
	int	i;

	if (!data->dongles)
		return ;
	i = 0;
	while (i < data->nb_coders)
	{
		pthread_mutex_destroy(&data->dongles[i].mutex);
		pthread_cond_destroy(&data->dongles[i].cond);
		free(data->dongles[i].queue.nodes);
		i++;
	}
	free(data->dongles);
}

void	cleanup_data(t_data *data)
{
	cleanup_coders(data);
	cleanup_dongles(data);
	pthread_mutex_destroy(&data->sim_lock);
	pthread_mutex_destroy(&data->write_lock);
}
