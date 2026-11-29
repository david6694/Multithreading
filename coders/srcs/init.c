/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   init.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:32:47 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:32:47 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

void	cleanup_partial_dongles(t_data *data, int count)
{
	int	j;

	j = 0;
	while (j < count)
	{
		pthread_mutex_destroy(&data->dongles[j].mutex);
		pthread_cond_destroy(&data->dongles[j].cond);
		free(data->dongles[j].queue.nodes);
		j++;
	}
	free(data->dongles);
	data->dongles = NULL;
}

int	cleanup_partial_coders(t_data *data, int count)
{
	int	j;

	j = 0;
	while (j < count)
	{
		pthread_mutex_destroy(&data->coders[j].lock);
		j++;
	}
	free(data->coders);
	data->coders = NULL;
	return (1);
}

static int	init_dongles(t_data *data)
{
	int	i;

	data->dongles = malloc(sizeof(t_dongle) * data->nb_coders);
	if (!data->dongles)
		return (1);
	i = 0;
	while (i < data->nb_coders)
	{
		memset(&data->dongles[i], 0, sizeof(t_dongle));
		data->dongles[i].id = i;
		if (pthread_mutex_init(&data->dongles[i].mutex, NULL) != 0)
			return (cleanup_partial_dongles(data, i), 1);
		if (pthread_cond_init(&data->dongles[i].cond, NULL) != 0)
			return (pthread_mutex_destroy(&data->dongles[i].mutex),
				cleanup_partial_dongles(data, i), 1);
		if (heap_init(&data->dongles[i].queue, data->nb_coders))
			return (pthread_cond_destroy(&data->dongles[i].cond),
				pthread_mutex_destroy(&data->dongles[i].mutex),
				cleanup_partial_dongles(data, i), 1);
		i++;
	}
	return (0);
}

static int	init_coders(t_data *data)
{
	int	i;

	data->coders = malloc(sizeof(t_coder) * data->nb_coders);
	if (!data->coders)
		return (1);
	i = 0;
	while (i < data->nb_coders)
	{
		data->coders[i].id = i + 1;
		data->coders[i].compiles_done = 0;
		data->coders[i].last_compile_time = 0;
		data->coders[i].left_dongle = &data->dongles[i];
		data->coders[i].right_dongle
			= &data->dongles[(i + 1) % data->nb_coders];
		data->coders[i].data = data;
		if (pthread_mutex_init(&data->coders[i].lock, NULL) != 0)
			return (cleanup_partial_coders(data, i));
		i++;
	}
	return (0);
}

int	init_data(t_data *data)
{
	data->sim_running = 1;
	data->coders = NULL;
	data->dongles = NULL;
	pthread_mutex_init(&data->sim_lock, NULL);
	pthread_mutex_init(&data->write_lock, NULL);
	if (init_dongles(data))
		return (1);
	if (init_coders(data))
		return (1);
	return (0);
}
