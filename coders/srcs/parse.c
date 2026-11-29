/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   parse.c                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:33:08 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:33:08 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

static int	ft_is_numeric(char *str)
{
	int	i;

	i = 0;
	if (str[i] == '-' || str[i] == '+')
		i++;
	if (str[i] == '\0')
		return (0);
	while (str[i])
	{
		if (str[i] < '0' || str[i] > '9')
			return (0);
		i++;
	}
	return (1);
}

static int	parse_scheduler(char *str, t_data *data)
{
	if (strcmp(str, "fifo") == 0)
		data->scheduler = CODEX_SCHED_FIFO;
	else if (strcmp(str, "edf") == 0)
		data->scheduler = CODEX_SCHED_EDF;
	else
		return (1);
	return (0);
}

static int	validate_values(t_data *data)
{
	if (data->nb_coders <= 0 || data->time_to_burnout <= 0)
		return (1);
	if (data->time_to_compile <= 0 || data->time_to_debug <= 0)
		return (1);
	if (data->time_to_refactor <= 0 || data->dongle_cooldown < 0)
		return (1);
	if (data->nb_compiles_req < 0)
		return (1);
	return (0);
}

static int	parse_numeric(int argc, char **argv, t_data *data)
{
	int	i;

	i = 1;
	while (i <= 7 && i < argc)
	{
		if (!ft_is_numeric(argv[i]))
			return (1);
		i++;
	}
	data->nb_coders = atoi(argv[1]);
	data->time_to_burnout = atoi(argv[2]);
	data->time_to_compile = atoi(argv[3]);
	data->time_to_debug = atoi(argv[4]);
	data->time_to_refactor = atoi(argv[5]);
	data->nb_compiles_req = atoi(argv[6]);
	data->dongle_cooldown = atoi(argv[7]);
	return (0);
}

int	parse_args(int argc, char **argv, t_data *data)
{
	if (argc != 9)
	{
		printf("Usage: ./Multithreading nb_coders t_burnout t_compile ");
		printf("t_debug t_refactor nb_compiles cooldown scheduler\n");
		return (1);
	}
	if (parse_numeric(argc, argv, data))
		return (printf("Error: invalid numeric argument\n"), 1);
	if (parse_scheduler(argv[8], data))
		return (printf("Error: scheduler must be 'fifo' or 'edf'\n"), 1);
	if (validate_values(data))
		return (printf("Error: values must be positive\n"), 1);
	return (0);
}
