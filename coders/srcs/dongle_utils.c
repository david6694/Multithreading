/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle_utils.c                                     :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:32:14 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:32:14 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

static long	get_priority(t_coder *coder)
{
	long	priority;

	if (coder->data->scheduler == CODEX_SCHED_FIFO)
		priority = get_time_ms();
	else
	{
		pthread_mutex_lock(&coder->lock);
		priority = coder->last_compile_time + coder->data->time_to_burnout;
		pthread_mutex_unlock(&coder->lock);
	}
	return (priority);
}

static int	can_take_dongle(t_coder *coder, t_dongle *dongle)
{
	if (dongle->is_used)
		return (0);
	if (get_time_ms() < dongle->available_at)
		return (0);
	if (dongle->queue.size > 0
		&& heap_peek_id(&dongle->queue) != coder->id)
		return (0);
	return (1);
}

static void	wait_for_dongle(t_dongle *dongle)
{
	struct timespec	wake_at;

	if (!dongle->is_used && get_time_ms() < dongle->available_at)
	{
		wake_at.tv_sec = dongle->available_at / 1000;
		wake_at.tv_nsec = (dongle->available_at % 1000) * 1000000;
		pthread_cond_timedwait(&dongle->cond, &dongle->mutex, &wake_at);
	}
	else
		pthread_cond_wait(&dongle->cond, &dongle->mutex);
}

void	request_dongle(t_coder *coder, t_dongle *dongle)
{
	long	prio;

	prio = get_priority(coder);
	pthread_mutex_lock(&dongle->mutex);
	heap_push(&dongle->queue, coder->id, prio);
	while (!can_take_dongle(coder, dongle))
	{
		if (!is_sim_running(coder->data))
		{
			pthread_mutex_unlock(&dongle->mutex);
			return ;
		}
		wait_for_dongle(dongle);
	}
	heap_pop(&dongle->queue);
	dongle->is_used = 1;
	pthread_mutex_unlock(&dongle->mutex);
}

/*
** Libère le dongle et applique le cooldown.
** Broadcast pour réveiller tous les coders en attente.
*/
void	free_dongle(t_dongle *dongle, long cooldown)
{
	pthread_mutex_lock(&dongle->mutex);
	dongle->is_used = 0;
	dongle->available_at = get_time_ms() + cooldown;
	pthread_cond_broadcast(&dongle->cond);
	pthread_mutex_unlock(&dongle->mutex);
}
