/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   heap.c                                             :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: MYLOGIN <MYLOGIN@student.42.fr>            +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/07/18 00:00:00 by MYLOGIN           #+#    #+#             */
/*   Updated: 2026/07/18 00:00:00 by MYLOGIN          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "codexion.h"

static void	sift_up(t_heap *h, int i)
{
	int			parent;
	t_heap_node	tmp;

	if (i == 0)
		return ;
	parent = (i - 1) / 2;
	if (h->nodes[parent].key <= h->nodes[i].key)
		return ;
	tmp = h->nodes[i];
	h->nodes[i] = h->nodes[parent];
	h->nodes[parent] = tmp;
	sift_up(h, parent);
}

static void	sift_down(t_heap *h, int i)
{
	int			left;
	int			right;
	int			smallest;
	t_heap_node	tmp;

	left = 2 * i + 1;
	right = 2 * i + 2;
	smallest = i;
	if (left < h->size && h->nodes[left].key < h->nodes[smallest].key)
		smallest = left;
	if (right < h->size && h->nodes[right].key < h->nodes[smallest].key)
		smallest = right;
	if (smallest == i)
		return ;
	tmp = h->nodes[i];
	h->nodes[i] = h->nodes[smallest];
	h->nodes[smallest] = tmp;
	sift_down(h, smallest);
}

void	heap_push(t_heap *h, int coder_id, long key)
{
	h->nodes[h->size].coder_id = coder_id;
	h->nodes[h->size].key = key;
	h->size++;
	sift_up(h, h->size - 1);
}

void	heap_remove(t_heap *h, int coder_id)
{
	int	i;

	i = 0;
	while (i < h->size && h->nodes[i].coder_id != coder_id)
		i++;
	if (i >= h->size)
		return ;
	h->size--;
	if (i < h->size)
	{
		h->nodes[i] = h->nodes[h->size];
		sift_down(h, i);
		sift_up(h, i);
	}
}

int	heap_min_id(t_heap *h)
{
	if (h->size == 0)
		return (-1);
	return (h->nodes[0].coder_id);
}
