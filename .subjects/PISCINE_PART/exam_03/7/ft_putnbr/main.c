#include <unistd.h>

void	ft_putnbr(int nb);

int	main(void)
{
	int	v[] = {0, 7, 42, -42, 10, -9, 100, 2147483647, -2147483648, 1000000};
	int	i;

	i = 0;
	while (i < 10)
	{
		ft_putnbr(v[i]);
		write(1, "\n", 1);
		i++;
	}
	return (0);
}
