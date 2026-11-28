/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   ft_init_more_utils.c                               :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/27 10:30:57 by vduryee           #+#    #+#             */
/*   Updated: 2026/11/28 21:01:07 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "structs.h"
#include "helpers.h"

int	fill_stack(t_stack *a, size_t n, char **args)
{
	size_t	i;
	size_t	j;
	int		save;

	i = 0;
	while (n > i)
	{
		if (!conv_int(args[i], &save))
			return (0);
		j = 0;
		while (i > j)
		{
			if (a->values[n - 1 - j] == save)
				return (0);
			j++;
		}
		a->values[n - 1 - i] = save;
		i++;
	}
	a->size = n;
	return (1);
}

int	parse_flags(t_data *d, int ac, char **av)
{
	int	i;
	int	algo;

	d->algo = 0;
	d->bench = 0;
	i = 1;
	while (i < ac && av[i][0] == '-' && av[i][1] == '-')
	{
		algo = algo_selector(av[i]);
		if (algo != -1)
			d->algo = algo;
		else if (!ft_strcmp(av[i], "--bench"))
			d->bench = 1;
		else
			return (-1);
		i++;
	}
	return (i);
}
