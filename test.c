
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "bonus.h"
#include "helpers.h"

static int check_args(char *str)
{
	const char *args[11] = {"sa", "sb", "ss", "pa", "pb", "ra",
								   "rb", "rr", "rra", "rrb", "rrr"};
	int i;

	i = 0;
	while (i < 11)
	{
		if (!strcmp(str, args[i]))
			return (i + 1);
		i++;
	}
	return (0);
}

static void exec_args(int args, t_data *d)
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

static void checker_helper(t_data d)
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

void ft_free_all(t_data *d, char *str)
{
	write (2, "Error\n", 6);
	free(str);
	free(d->a.values);
	free(d->b.values);
}

int	check_args_helper(t_data *d, char *str)
{
	int	args;

	args = 0;
	args = (check_args(str));
	if (!args)
	{
		ft_free_all(d, str);
		return (0);
	}
	return (args);
}

static void	read_helper(t_data *d)
{
	char	c;
	char	*str;
	int 	j;
	int		too_long;

	j = 0;
	too_long = 0;
	str = malloc(5);
	while (read(0, &c, 1))
	{
		if (c != '\n')
		{
			if (j < 4)
				str[j++] = c;
			else
				too_long = 1;
			continue;
		}
		if (too_long || j >= 4)
		{
			ft_free_all(d, str);
			return ;
		}
		str[j] = '\0';
		j = 0;
		if (check_args_helper(d, str))
			exec_args(check_args_helper(d, str), d);
	}
	free(str);
}

int main(int ac, char **av)
{
	t_data d;

	if (ac >= 2)
	{
		d.init = ft_init(&d, ac, av);
		if (!d.init)
			write (2, "Error\n", 6);
		else
		{
			read_helper(&d);
			checker_helper(d);
		}
		free(d.a.values);
		free(d.b.values);
	}
	return (0);
}
