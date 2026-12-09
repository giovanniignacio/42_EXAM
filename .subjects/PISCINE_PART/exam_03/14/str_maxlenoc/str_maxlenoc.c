#include <unistd.h>

static int	slen(char *s)
{
	int	i;

	i = 0;
	while (s[i])
		i++;
	return (i);
}

static int	contains(char *hay, char *sub, int len)
{
	int	i;
	int	j;

	i = 0;
	while (hay[i])
	{
		j = 0;
		while (j < len && hay[i + j] && hay[i + j] == sub[j])
			j++;
		if (j == len)
			return (1);
		i++;
	}
	return (len == 0);
}

int	main(int ac, char **av)
{
	int	len;
	int	start;
	int	k;

	if (ac >= 2)
	{
		len = slen(av[1]);
		while (len > 0)
		{
			start = 0;
			while (start + len <= slen(av[1]))
			{
				k = 2;
				while (k < ac && contains(av[k], av[1] + start, len))
					k++;
				if (k == ac)
				{
					write(1, av[1] + start, len);
					write(1, "\n", 1);
					return (0);
				}
				start++;
			}
			len--;
		}
	}
	write(1, "\n", 1);
	return (0);
}
