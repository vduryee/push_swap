/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   radix_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alegaspa <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/26 10:51:47 by alegaspa          #+#    #+#             */
/*   Updated: 2026/12/07 16:31:36 by alegaspa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "structs.h"
#include "ops.h"

void	radix_sort(t_data *d)
{
	int	bit;
	int	size;
	int	i;

	size = d->a.capacity;
	bit = 0;
	while (size >> bit != 0)
	{
		i = d->a.size;
		while (i > 0)
		{
			if ((d->a.values[d->a.size - 1] >> bit & 1) == 0)
				push(&d->a, &d->b, &d->count, 'b');
			else
				rotate(&d->a, &d->count, 'a');
			i--;
		}
		while (d->b.size != 0)
			push(&d->b, &d->a, &d->count, 'a');
		bit++;
	}
}
