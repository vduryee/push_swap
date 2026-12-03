/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_checker_utils.c                              :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:08:14 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/03 14:37:14 by vduryee          ###   ########.fr       */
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

int	handle_error(char *str)
{
	write(2, "Error\n", 6);
	free(str);
	return (0);
}
