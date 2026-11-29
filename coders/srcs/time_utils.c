/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   time_utils.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:33:37 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:33:37 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

long	get_time_ms(void)
{
	struct timeval	tv;

	gettimeofday(&tv, NULL);
	return ((tv.tv_sec * 1000) + (tv.tv_usec / 1000));
}

long	elapsed_ms(t_data *data)
{
	return (get_time_ms() - data->start_time);
}

/*
  Usleep précis : on dort par petits incréments de 500µs
  et on vérifie que la simulation tourne toujours.
*/
void	ft_usleep(long ms, t_data *data)
{
	long	target;

	target = get_time_ms() + ms;
	while (get_time_ms() < target)
	{
		if (!is_sim_running(data))
			return ;
		usleep(500);
	}
}
