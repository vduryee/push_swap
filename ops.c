/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ops.c                                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/12 10:42:44 by alegaspa          #+#    #+#             */
/*   Updated: 2026/12/07 15:29:37 by alegaspa         ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "structs.h"
#include "ops.h"

void	swap(t_stack *s, t_counter *count, char c)
{
	size_t	tmp;

	if (!s || !count)
		return ;
	if (s->size > 1)
	{
		tmp = s->values[s->size - 1];
		s->values[s->size - 1] = s->values[s->size - 2];
		s->values[s->size - 2] = tmp;
	}
	if (c == 'a')
		count->sa++;
	else if (c == 'b')
		count->sb++;
	ft_printf("s%c\n", c);
}

void	push(t_stack *from, t_stack *to, t_counter *count, char c)
{
	if (!from || !to || !count)
		return ;
	if (from->size > 0)
	{
		if (to->size >= to->capacity)
			return ;
		to->values[to->size] = from->values[from->size - 1];
		from->values[from->size - 1] = 0;
		to->size++;
		from->size--;
	}
	if (c == 'a')
		count->pa++;
	else if (c == 'b')
		count->pb++;
	ft_printf("p%c\n", c);
}

void	rotate(t_stack *s, t_counter *count, char c)
{
	size_t	tmp;
	size_t	i;
	size_t	j;

	if (!s || !count)
		return ;
	if (s->size <= 1)
		return ;
	i = s->size - 1;
	tmp = s->values[i];
	while (i > 0)
	{
		j = i - 1;
		s->values[i] = s->values[j];
		i--;
	}
	s->values[j] = tmp;
	if (c == 'a')
		count->ra++;
	else if (c == 'b')
		count->rb++;
	ft_printf("r%c\n", c);
}

void	rev_rotate(t_stack *s, t_counter *count, char c)
{
	size_t	tmp;
	size_t	i;

	if (!s || !count)
		return ;
	if (s->size <= 1)
		return ;
	i = 0;
	tmp = s->values[i];
	while (i + 1 < s->size)
	{
		s->values[i] = s->values[i + 1];
		i++;
	}
	s->values[i] = tmp;
	if (c == 'a')
		count->rra++;
	else if (c == 'b')
		count->rrb++;
	ft_printf("rr%c\n", c);
}
