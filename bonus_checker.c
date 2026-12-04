/* ************************************************************************** */
/*                                                                            */
/*                                                        :::      ::::::::   */
/*   bonus_checker.c                                    :+:      :+:    :+:   */
/*                                                    +:+ +:+         +:+     */
/*   By: vduryee <vduryee@student.42angouleme.fr    +#+  +:+       +#+        */
/*                                                +#+#+#+#+#+   +#+           */
/*   Created: 2026/12/03 14:18:41 by vduryee           #+#    #+#             */
/*   Updated: 2026/12/04 14:18:38 by vduryee          ###   ########.fr       */
/*                                                                            */
/* ************************************************************************** */

#include "bonus.h"

int	check_args(char *str)
{
	const char	*args[11] = {"sa", "sb", "ss", "pa", "pb", "ra",
		"rb", "rr", "rra", "rrb", "rrr"};
	int			i;

	i = 0;
	while (i < 11)
	{
		if (!ft_strcmp(str, args[i]))
			return (i + 1);
		i++;
	}
	return (0);
}

static void	exec_args(int args, t_data *d)
{
	if (args == 1)
		swap(&d->a, &d->count, 'a');
	if (args == 2)
		swap(&d->b, &d->count, 'b');
	if (args == 3)
		dswap(&d->a, &d->b, &d->count);
	if (args == 4)
		push(&d->b, &d->a, &d->count, 'a');
	if (args == 5)
		push(&d->a, &d->b, &d->count, 'b');
	if (args == 6)
		rotate(&d->a, &d->count, 'a');
	if (args == 7)
		rotate(&d->b, &d->count, 'b');
	if (args == 8)
		drotate(&d->a, &d->b, &d->count);
	if (args == 9)
		rev_rotate(&d->a, &d->count, 'a');
	if (args == 10)
		rev_rotate(&d->b, &d->count, 'b');
	if (args == 11)
		drev_rotate(&d->a, &d->b, &d->count);
}

static void	checker_helper(t_data d)
{
	size_t	i;

	i = 0;
	if (d.a.size != 0 && d.b.size == 0)
	{
		while (i < d.a.size - 1)
		{
			if (d.a.values[i] < d.a.values[i + 1])
			{
				write(1, "KO\n", 3);
				return ;
			}
			i++;
		}
	}
	if (d.b.size != 0)
	{
		write(1, "KO\n", 3);
		return ;
	}
	write(1, "OK\n", 3);
}

static int	read_helper(t_data *d, int j, int too_long)
{
	char	c;
	char	str[8];

	while (read(0, &c, 1) > 0)
	{
		if (c != '\n')
		{
			if (j < 4)
				str[j++] = c;
			else
				too_long = 1;
			continue ;
		}
		str[j] = '\0';
		if (too_long || j >= 4 || !check_args_helper(str))
			return (handle_error());
		j = 0;
		exec_args(check_args_helper(str), d);
	}
	if (j != 0 || too_long)
		return (handle_error());
	return (1);
}

int	main(int ac, char **av)
{
	t_data	d;
	int		read;
	int 	i;
	int		j;
	int		too_long;

	read = 0;
	i = 0;
	j = 0;
	too_long = 0;
	if (ac < 2)
		return (0);
	while (i++ < ac && av[i][0] == '-' && av[i][1] == '-')
		return (handle_error());
	d.init = ft_init(&d, ac, av);
	if (!d.init)
	{
		free_stacks(&d);	
		return (handle_error());
	}
	read = read_helper(&d, j, too_long);
	if (read)
		checker_helper(d);
	free_stacks(&d);
	return (0);
}
