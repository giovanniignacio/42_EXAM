#include <unistd.h>

static void	putnbr(int n)
{
	char	c;

	if (n >= 10)
		putnbr(n / 10);
	c = n % 10 + '0';
	write(1, &c, 1);
}

int	main(int ac, char **av)
{
	int		cnt[26];
	int		i;
	int		first;
	char	c;

	i = 0;
	while (i < 26)
		cnt[i++] = 0;
	if (ac == 2)
	{
		i = -1;
		while (av[1][++i])
			if ((av[1][i] | 32) >= 'a' && (av[1][i] | 32) <= 'z')
				cnt[(av[1][i] | 32) - 'a']++;
		first = 1;
		i = -1;
		while (av[1][++i])
		{
			c = av[1][i] | 32;
			if (c >= 'a' && c <= 'z' && cnt[c - 'a'] > 0)
			{
				if (!first)
					write(1, ", ", 2);
				putnbr(cnt[c - 'a']);
				write(1, &c, 1);
				cnt[c - 'a'] = 0;
				first = 0;
			}
		}
	}
	write(1, "\n", 1);
	return (0);
}
