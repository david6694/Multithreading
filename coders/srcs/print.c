#include "../includes/multithreading.h"

void	print_action(t_data *data, int coder_id, char *msg)
{
	long	timestamp;

	pthread_mutex_lock(&data->write_lock);
	if (is_sim_running(data))
	{
		timestamp = elapsed_ms(data);
		printf("%ld %d %s\n", timestamp, coder_id, msg);
	}
	pthread_mutex_unlock(&data->write_lock);
}
