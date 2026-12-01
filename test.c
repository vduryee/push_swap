
#include <unistd.h>
#include <stdio.h>
#include <string.h>
#include "bonus.h"

static int check_args(char *str)
{
	static const char *args[11] = {"sa\n", "sb\n", "ss\n", "pa\n", "pb\n", "ra\n",
								   "rb\n", "rr\n", "rra\n", "rrb\n", "rrr\n"};
	int i;

	i = 0;
	while (i < 11)
	{
		if (!strcmp(str, args[i]))
			return (1);
		i++;
	}
	return (0);
}

// int is_return(char c)
// {
// 	if (c == )
// }

int main()
{
	char **buffer;
	char str[5];
	char c;
	int i = 0;
	int j = 0;
	int len = 0;

	buffer = malloc(sizeof(char *) * 5);
	while (read(0, &c, 1))
	{
		str[j++] = c;
		if (c == 10)
		{
			str[j] = '\0';
			len = strlen(str);
			// buffer[i] = malloc(sizeof(char) * len + 1);
			strdup(buffer[i], str);
			printf("strcpy debug buffer[%d]: %s\n", i, buffer[i]);
			len = strlen(buffer[i]);
		}
		if (len == 3 || len == 4)
		{
			if (check_args(buffer[i]))
			{
				i++;
				j = 0;
			}
			else
			{
				write(2, "Error\n", 6);
				return 0;
			}
		}
	}
	buffer[4] = 0;
	i = 0;
	while (buffer[i] != 0)
	{
		printf("buffer[%d]: %s", i, buffer[i]);
		if (check_args(buffer[i]))
		{
			i++;
		}
	}
	write(1, "OK\n", 3);
	return 0;
}