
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
		push(&d->a, &d->b, &d->count, 'a');
	if (args == 5)
		push(&d->b, &d->a, &d->count, 'b');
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

static int checker_helper(t_data d)
{
	size_t	i;

	i = 0;
	while (i < d.a.size -1)
	{
		if (d.a.values[i] < d.a.values[i + 1])
			return (0);
		i++;
	}
	return (1);
}

int main(int ac, char **av)
{
	t_data d;
	char **tab;
	char str[5];
	char c;
	int args = 0;
	int i = 0;
	int j = 0;
	int too_long = 0;
	int	ok = 0;
	// size_t bytes_read;
	(void)av;
	if (ac >= 2)
	{
		d.init = ft_init(&d, ac, av);
		if (!d.init)
			write (2, "Error\n", 6);
		else
		{
			tab = malloc(sizeof(char *) * 5);
			while (/*(bytes_read = */read(0, &c, 1))/* > 0)*/
			{
				if (c != '\n')
				{
					if (j < (int)sizeof(str) - 1)
						str[j++] = c;
					else
						too_long = 1;
					continue;
				}
				if (too_long || j >= (int)sizeof(str) - 1)
				{
					write(2, "Error\n", 6);
					return (0);
				}
				str[j] = '\0';
				tab[i] = strdup(str);
				if (check_args(tab[i]))
				{
					i++;
					j = 0;
				}
				else
				{
					write(2, "Error\n", 6);
					return (0);
				}
			}
			tab[4] = 0;
			i = 0;
			while (tab[i] != 0)
			{
				printf("tab[%d]: %s\n", i, tab[i]);
				args = (check_args(tab[i]));
				if (args)
				{
					exec_args(args, &d);
					i++;
				}
			}
			ok = checker_helper(d);
			if (ok)
				write(1, "OK\n", 3);
			else
				write(1, "KO\n", 3);
		}
	}
	return (0);
}
