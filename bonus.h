/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:34:35 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/04 13:39:37 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BONUS_H
# define BONUS_H

# include <unistd.h>
# include "structs.h"
# include "helpers.h"

void	swap(t_stack *s, t_counter *count, char c);
void	push(t_stack *from, t_stack *to, t_counter *count, char c);
void	rev_rotate(t_stack *s, t_counter *count, char c);
void	rotate(t_stack *s, t_counter *count, char c);
void	dswap(t_stack *a, t_stack *b, t_counter *count);
void	drotate(t_stack *a, t_stack *b, t_counter *count);
void	drev_rotate(t_stack *a, t_stack *b, t_counter *count);
int		check_args_helper(char *str);
int		handle_error(void);
int		check_args(char *str);
void	free_stacks(t_data *d);

#endif