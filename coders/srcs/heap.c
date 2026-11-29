/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: dgarrido <dgarrido@student.42.fr>          +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/04/23 17:32:38 by dgarrido          #+#    #+#             */
/*   Updated: 2026/04/23 17:32:38 by dgarrido         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "../includes/multithreading.h"

int	heap_init(t_heap *heap, int capacity)
{
	heap->nodes = malloc(sizeof(t_heap_node) * capacity);
	if (!heap->nodes)
		return (1);
	heap->size = 0;
	heap->capacity = capacity;
	return (0);
}

void	heap_push(t_heap *heap, int coder_id, long priority)
{
	int			i;
	int			parent;
	t_heap_node	tmp;

	if (heap->size >= heap->capacity)
		return ;
	i = heap->size;
	heap->nodes[i].coder_id = coder_id;
	heap->nodes[i].priority = priority;
	heap->size++;
	while (i > 0)
	{
		parent = (i - 1) / 2;
		if (heap->nodes[i].priority >= heap->nodes[parent].priority)
			break ;
		tmp = heap->nodes[i];
		heap->nodes[i] = heap->nodes[parent];
		heap->nodes[parent] = tmp;
		i = parent;
	}
}

int	heap_peek_id(t_heap *heap)
{
	if (heap->size == 0)
		return (-1);
	return (heap->nodes[0].coder_id);
}

static void	sift_down(t_heap *heap)
{
	int			i;
	int			min;
	int			left;
	t_heap_node	tmp;

	i = 0;
	while (1)
	{
		min = i;
		left = 2 * i + 1;
		if (left < heap->size
			&& heap->nodes[left].priority < heap->nodes[min].priority)
			min = left;
		if (left + 1 < heap->size
			&& heap->nodes[left + 1].priority < heap->nodes[min].priority)
			min = left + 1;
		if (min == i)
			break ;
		tmp = heap->nodes[i];
		heap->nodes[i] = heap->nodes[min];
		heap->nodes[min] = tmp;
		i = min;
	}
}

void	heap_pop(t_heap *heap)
{
	if (heap->size == 0)
		return ;
	heap->size--;
	heap->nodes[0] = heap->nodes[heap->size];
	sift_down(heap);
}
