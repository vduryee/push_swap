/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus.h                                            :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/11/25 16:34:35 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/01 10:49:37 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#ifndef BONUS_H
# define BONUS_H

# include <stdlib.h>
# include <unistd.h>
# include "structs.h"
# include "helpers.h"

void	swap(t_stack *s, t_counter *count, char c);
void	push(t_stack *from, t_stack *to, t_counter *count, char c);
void	rev_rotate(t_stack *s, t_counter *count, char c);
void	rotate(t_stack *s, t_counter *count, char c);

#endif