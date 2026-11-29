/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   main.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:32:53 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:32:53 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

static void	cleanup_start_failure(t_data *data, int started)
{
	stop_simulation(data);
	broadcast_all_dongles(data);
	join_started_threads(data, started);
}

static void	join_all_coders(t_data *data)
{
	int	i;

	i = 0;
	while (i < data->nb_coders)
	{
		pthread_join(data->coders[i].thread, NULL);
		i++;
	}
}

static int	start_threads(t_data *data, int *started)
{
	int	i;

	data->start_time = get_time_ms();
	*started = 0;
	i = 0;
	while (i < data->nb_coders)
	{
		data->coders[i].last_compile_time = data->start_time;
		if (pthread_create(&data->coders[i].thread, NULL,
				&coder_routine, &data->coders[i]) != 0)
			return (1);
		(*started)++;
		i++;
	}
	return (0);
}

static int	start_simulation(t_data *data)
{
	pthread_t	monitor;
	int			started;

	if (start_threads(data, &started))
		return (cleanup_start_failure(data, started), 1);
	if (pthread_create(&monitor, NULL, &monitor_routine, data) != 0)
		return (cleanup_start_failure(data, started), 1);
	pthread_join(monitor, NULL);
	join_all_coders(data);
	return (0);
}

int	main(int argc, char **argv)
{
	t_data	data;

	memset(&data, 0, sizeof(t_data));
	if (parse_args(argc, argv, &data))
		return (1);
	if (init_data(&data))
	{
		cleanup_data(&data);
		return (1);
	}
	if (start_simulation(&data))
	{
		cleanup_data(&data);
		return (1);
	}
	cleanup_data(&data);
	return (0);
}
