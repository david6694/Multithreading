/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   dongle.c                                           :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:32:32 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:32:32 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

static void	get_ordered_dongles(t_coder *coder,
	t_dongle **first, t_dongle **second)
{
	if (coder->left_dongle->id < coder->right_dongle->id)
	{
		*first = coder->left_dongle;
		*second = coder->right_dongle;
	}
	else
	{
		*first = coder->right_dongle;
		*second = coder->left_dongle;
	}
}

void	take_dongles(t_coder *coder)
{
	t_dongle	*first;
	t_dongle	*second;

	get_ordered_dongles(coder, &first, &second);
	request_dongle(coder, first);
	if (!is_sim_running(coder->data))
		return ;
	print_action(coder->data, coder->id, "has taken a dongle");
	if (coder->data->nb_coders == 1)
		return ;
	request_dongle(coder, second);
	if (!is_sim_running(coder->data))
		return ;
	print_action(coder->data, coder->id, "has taken a dongle");
}

void	release_dongles(t_coder *coder)
{
	free_dongle(coder->left_dongle, coder->data->dongle_cooldown);
	if (coder->data->nb_coders > 1)
		free_dongle(coder->right_dongle, coder->data->dongle_cooldown);
}
