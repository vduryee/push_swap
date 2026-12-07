/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   merge_sort.c                                       :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: alegaspa <marvin@42.fr>                    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/01 13:34:49 by alegaspa          #+#    #+#             */
/*   Updated: 2026/12/07 15:25:26 by alegaspa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "structs.h"
#include "ops.h"
#include <stdio.h>

static int	search_rev_streak(t_data *d)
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
			if (streak > 4)
				return (d->a.values[start]);
		}
		i--;
	}
	return (-1);
}

// fonction recherche one streak dans chaque stack, à modifié correctement		
static int	search_streak(t_data *d)
{
	int	streak;
	int	start;
	int	x;
	int	y;

	x = d->a.values[d->a.size - 1];
	y = d->a.values[d->a.size - 2];
	start = (int)d->a.size - 3;
	streak = 1;
	while (d->a.values[start] < d->a.values[start - streak])
		streak++;
	if (streak > 2 && x > start && y > start)
		return (1);
	return (0);
}

static int	last_streak_a(t_data *d)
{
	size_t	i;
	size_t	a_count;

	i = 1;
	a_count = 0;
	while (i < d->a.size + 1)
	{
		if (d->a.values[d->a.size - i] < d->a.values[d->a.size - (i + 1)])
			a_count++;
		else 
			break;
		i++;
	}
	if (a_count == d->a.size - 1)
		return (1);
	return (0);
}

static int	last_streak_b(t_data *d)
{
	size_t	i;
	size_t	b_count;

	i = 1;
	b_count = 0;
	while (i < d->b.size + 1)
	{
		if (d->b.values[d->b.size - i] < d->b.values[d->b.size - (i + 1)])
			b_count++;
		else 
			break;
		i++;
	}
	if (b_count == d->b.size - 1)
		return (1);
	return (0);
}


static int	count_streak_a(t_data *d)
{
	size_t	i;
	size_t	j;
	int	streak;

	i = 1;
	streak = 1;
	while (i < d->a.size + 1)
	{
		j = i;
		if (d->a.values[d->a.size - i] < d->a.values[d->a.size - (i + 1)])
		{
			while (d->a.values[d->a.size - j] < d->a.values[d->a.size - (j + 1)] && j < d->a.size + 1)
				j++;
			streak++;
			i = j;
		}
		i++;
	}
//	printf("%d\n", streak);
	return (streak);
}

static int	count_streak_b(t_data *d)
{
	size_t	i;
	size_t	j;
	int	streak;

	i = 1;
	streak = 1;
	while (i < d->b.size + 1)
	{
		j = i;
		if (d->b.values[d->b.size - i] < d->b.values[d->b.size - (i + 1)])
		{
			while (d->b.values[d->b.size - j] < d->b.values[d->b.size - (j + 1)] && j < d->b.size + 1)
				j++;
			streak++;
			i = j;
		}
		i++;
	}
	return (streak);
}

/*static void 	conquer_selector(t_data *d)
{
	if (count_streak_a(d) == count_streak_b(d) || count_streak_a(d) == (count_streak_b(d) +1))
		conquer_b(d);
	else
		conquer_a(d);
} */






int	max_seeker_in_a(t_data *d)
{
	int	a_finder;
	size_t	i;

	i = 0;
	a_finder = d->a.values[0];
	while (i < d->a.capacity)
	{
		if (d->a.values[i] > a_finder)
			a_finder = d->a.values[i];
		i++;
	}
/*	if (a_finder > d->b.values[d->b.size - 1])
		return (1);*/
	return (a_finder);
}

int	max_seeker_in_b(t_data *d)
{
	int	b_finder;
	size_t	i;

	i = 0;
	b_finder = d->b.values[0];
	while (i < d->a.capacity)
	{
		if (d->b.values[i] > b_finder)
			b_finder = d->b.values[i];
		i++;
	}
/*	if (b_finder > d->a.values[d->a.size - 1] )
		return (1);*/
	return (b_finder);
}

void	conquer_a(t_data *d)
{
// A tester quand le selecteur de de conquer sera codé
/*	while (search_streak(d) == 0)
		rotate(&d->a, &d->count, 'a');*/
	while (d->b.values[d->b.size - 1] < d->b.values[d->b.size - 2])
	{
		if (d->a.values[d->a.size - 1] > d->a.values[d->a.size - 2] && d->a.values[d->a.size - 1] < d->a.values[d->a.size - 3])
			swap(&d->a, &d->count, 'a');
		else if (d->b.values[d->b.size - 1] < d->a.values[d->a.size - 1] || (max_seeker_in_a(d) == d->a.values[0] && max_seeker_in_a(d) < d->b.values[d->b.size - 1]) || (d->a.values[0] < d->b.values[d->b.size - 1] && search_streak(d) == 1))
		{
			push(&d->b, &d->a, &d->count, 'a');
			printf("1");
			rotate(&d->a, &d->count, 'a');
			
		}
		else if (d->b.values[d->b.size - 1] > d->a.values[d->a.size - 1])
		{
			printf("2");
			rotate(&d->a, &d->count, 'a');
		}
	}
	if (max_seeker_in_a(d) < d->b.values[d->b.size - 1]/* && d->b.values[d->b.size - 1] == ((int)d->a.capacity - 1)*/)
	{
		if (d->b.size == 1)
		{
			while (d->a.values[0] != (d->b.values[d->b.size - 1]) - 1)
				rotate(&d->a, &d->count, 'a');
			push(&d->b, &d->a, &d->count, 'a');
			rotate(&d->a, &d->count, 'a');
			return ;
		}
		push(&d->b, &d->a, &d->count, 'a');
		if (d->a.values[d->a.size - 1] > d->a.values[d->a.size - 2])
		{
			swap(&d->a, &d->count, 'a');
			rotate(&d->a, &d->count, 'a');
		}
		rotate(&d->a, &d->count, 'a');
	}
	else
	{
		while (d->b.values[d->b.size - 1] > d->a.values[d->a.size - 1] && search_streak(d) == 0)
		{
			printf("3");
			rotate(&d->a, &d->count, 'a');
		}
		push(&d->b, &d->a, &d->count, 'a');
		if (d->a.values[d->a.size - 1] > d->a.values[d->a.size - 2])
			swap(&d->a, &d->count, 'a');
		while (d->a.values[d->a.size - 1] > d->a.values[0])
		{
			printf("4");
			rotate(&d->a, &d->count, 'a');
		}
	}
}

void	conquer_b(t_data *d)
{
/*	if (d->a.values[d->a.size - 1] > d->a.values[d->a.size - 2])
			swap(&d->a, &d->count, 'a');*/
	while (d->a.values[d->a.size - 1] < d->a.values[d->a.size - 2])
	{
	
		if (d->a.values[d->a.size - 1] < d->b.values[d->b.size - 1] || (max_seeker_in_b(d) == d->b.values[0] && max_seeker_in_b(d) < d->a.values[d->a.size - 1]))
		{
			push(&d->a, &d->b, &d->count, 'b');
			rotate(&d->b, &d->count, 'b');
		}
		else if (d->a.values[d->a.size - 1] > d->b.values[d->b.size - 1])
		{
			printf("5");
			rotate(&d->b, &d->count, 'b');
		}
	}
	if (max_seeker_in_b(d) < d->a.values[d->a.size - 1] /* && d->a.values[d->a.size - 1] == ((int)d->a.capacity - 1)*/)
	{	
		while (d->b.values[0] != max_seeker_in_b(d))
		{
			printf("6");
			rotate(&d->b, &d->count, 'b');
		}
		push(&d->a, &d->b, &d->count, 'b');
		rotate(&d->b, &d->count, 'b');
	}
	else
	{
		while (d->b.values[d->b.size - 1] < d->a.values[d->a.size - 1])
		{
			printf("7");
			rotate(&d->b, &d->count, 'b');
		}
		push(&d->a, &d->b, &d->count, 'b');
		while (d->b.values[d->b.size - 1] > d->b.values[0])
		{
			printf("8");
			rotate(&d->b, &d->count, 'b');
		}
	}
}

void	last_merge(t_data *d)
{
	while (d->b.size != 0)
	{
		if (d->b.values[d->b.size - 1] < d->a.values[d->a.size - 1])
		{
			push(&d->b, &d->a, &d->count, 'a');
			rotate(&d->a, &d->count, 'a');
		}
		else
			rotate(&d->a, &d->count, 'a');
	}
	if (d->a.values[d->a.size - 1] == (int)d->a.capacity - 1)
		rotate(&d->a, &d->count, 'a');
/*	if (max_seeker_in_a(d) < d->b.values[d->b.size - 1])
	{
		if (d->b.size == 1)
		{
			while (d->a.values[0] != (d->b.values[d->b.size - 1]) - 1)
				rotate(&d->a, &d->count, 'a');
			push(&d->b, &d->a, &d->count, 'a');
			rotate(&d->a, &d->count, 'a');
			return ;
		}
		push(&d->b, &d->a, &d->count, 'a');
		if (d->a.values[d->a.size - 1] > d->a.values[d->a.size - 2])
		{
			swap(&d->a, &d->count, 'a');
			rotate(&d->a, &d->count, 'a');
		}
		rotate(&d->a, &d->count, 'a');
	}
	else
	{
		while (d->b.values[d->b.size - 1] > d->a.values[d->a.size - 1] && search_streak(d) == 0)
			rotate(&d->a, &d->count, 'a');
		push(&d->b, &d->a, &d->count, 'a');
		if (d->a.values[d->a.size - 1] > d->a.values[d->a.size - 2])
			swap(&d->a, &d->count, 'a');
		while (d->a.values[d->a.size - 1] > d->a.values[0])
			rotate(&d->a, &d->count, 'a');
	}*/
}


void	merge_sort(t_data *d)
{
	int	i;

	i = d->a.capacity;
	while (i > 0/*(d->b.size) - (d->a.size) > 5*/)
	{	
		while (d->a.values[d->a.size - 1] !=  search_rev_streak(d))
		{
			if (d->a.values[d->a.size - 2] > d->a.values[d->a.size - 1] && d->a.values[d->a.size - 1] > d->a.values[d->a.size - 3])
				swap(&d->a, &d->count, 'a');
			else
			{
				rotate(&d->a, &d->count, 'a');
				i--;
			}
		}
		push(&d->a, &d->b, &d->count, 'b');
		i--;
		while (d->a.values[d->a.size - 1] < d->b.values[d->b.size - 1])
		{
			push(&d->a, &d->b, &d->count, 'b');
			i--;
		}
		if (d->a.values[d->a.size -1 ] > d->b.values[d->b.size - 1] && d->a.values[d->a.size - 1] < d->b.values[d->b.size - 2])
		{
			push(&d->a, &d->b, &d->count, 'b');
			swap(&d->b, &d->count, 'b');
			i--;
		}
	}
	while (last_streak_a(d) != 1 || last_streak_b(d) != 1)
	{

		if (count_streak_a(d) == count_streak_b(d))
			conquer_b(d);			
		else if (count_streak_a(d) - count_streak_b(d) == 1)
			conquer_b(d);
		else if (count_streak_a(d) - count_streak_b(d) > 1)
			conquer_b(d);
		else
			conquer_a(d);
	}
	last_merge(d);
/*	conquer_a(d);
	conquer_a(d);
	conquer_b(d);
	conquer_b(d);
	conquer_b(d);
	conquer_a(d);
	conquer_a(d);
	conquer_a(d);
	conquer_b(d);
	conquer_b(d);
	conquer_b(d);
	conquer_b(d);
	conquer_a(d);
	conquer_b(d);
	conquer_b(d);
	conquer_a(d);*/
}
