/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_checker_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:08:14 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/04 13:39:24 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus.h"

int	check_args_helper(char *str)
{
	int	args;

	args = 0;
	args = (check_args(str));
	if (!args)
		return (0);
	return (args);
}

int	handle_error(void)
{
	write(2, "Error\n", 6);
	return (0);
}

void	free_stacks(t_data *d)
{
	free(d->a.values);
	free(d->b.values);
}
