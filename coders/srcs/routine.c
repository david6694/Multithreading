/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   routine.c                                          :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:33:24 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:33:24 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

static void	action_compile(t_coder *coder)
{
	pthread_mutex_lock(&coder->lock);
	coder->last_compile_time = get_time_ms();
	coder->compiles_done++;
	pthread_mutex_unlock(&coder->lock);
	print_action(coder->data, coder->id, "is compiling");
	ft_usleep(coder->data->time_to_compile, coder->data);
}

static void	action_debug(t_coder *coder)
{
	print_action(coder->data, coder->id, "is debugging");
	ft_usleep(coder->data->time_to_debug, coder->data);
}

static void	action_refactor(t_coder *coder)
{
	print_action(coder->data, coder->id, "is refactoring");
	ft_usleep(coder->data->time_to_refactor, coder->data);
}

static int	coder_finished(t_coder *coder)
{
	if (coder->data->nb_compiles_req == -1)
		return (0);
	pthread_mutex_lock(&coder->lock);
	if (coder->compiles_done >= coder->data->nb_compiles_req)
	{
		pthread_mutex_unlock(&coder->lock);
		return (1);
	}
	pthread_mutex_unlock(&coder->lock);
	return (0);
}

void	*coder_routine(void *arg)
{
	t_coder	*coder;

	coder = (t_coder *)arg;
	if (coder->id % 2 == 0)
		ft_usleep(1, coder->data);
	while (is_sim_running(coder->data) && !coder_finished(coder))
	{
		take_dongles(coder);
		if (!is_sim_running(coder->data))
			break ;
		action_compile(coder);
		release_dongles(coder);
		if (!is_sim_running(coder->data) || coder_finished(coder))
			break ;
		action_debug(coder);
		if (!is_sim_running(coder->data))
			break ;
		action_refactor(coder);
	}
	return (NULL);
}
