/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alegaspa <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:34:49 by alegaspa          #+#    #+#             */
/*   Updated: 2026/12/01 17:19:03 by alegaspa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "structs.h"
#include "ops.h"

static int	search_streak(t_data *d)
{
	int	i;
	int	streak;
	int	start;

	i = (int)d->a.capacity;
	streak = 0;
	start = 0;
	while (i > 0)
	{
		if (d->a.values[d->a.size - 1] > d->a.values[d->a.size - 2])
		{
			start = i;
			streak = 1;
			while (d->a.values[start] > d->a.values[start - streak])
				streak++;
			if (streak > 3)
				return (d->a.values[start]);
		}
		i--;
	}
	return (0);
}
			


void	merge_sort(t_data *d)
{
	while ((d->a.size) - (d->b.size) > 5)
	{	
		while (d->a.values[d->a.size - 1] !=  search_streak(d))
		{
			if (d->a.values[d->a.size - 2] > d->a.values[d->a.size - 1] && d->a.values[d->a.size - 1] > d->a.values[d->a.size - 3])
				swap(&d->a, &d->count, 'a');
			else
				rotate(&d->a, &d->count, 'a');
		}
		push(&d->a, &d->b, &d->count, 'b');
		while (d->a.values[d->a.size - 1] < d->b.values[d->b.size - 1])
			push(&d->a, &d->b, &d->count, 'b');
		if (d->a.values[d->a.size -1 ] > d->b.values[d->b.size - 1] && d->a.values[d->a.size - 1] < d->b.values[d->b.size - 2])
		{
			push(&d->a, &d->b, &d->count, 'b');
			swap(&d->b, &d->count, 'b');
		}
	}
}
