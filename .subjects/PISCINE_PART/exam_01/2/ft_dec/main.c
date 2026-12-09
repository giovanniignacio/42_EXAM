#include <stdio.h>

void	ft_dec(int *nbr);

int	main(void)
{
	int	v[] = {5, 1, 0, -1, -42, 2147483647, 100};
	int	i;
	int	x;

	i = 0;
	while (i < 7)
	{
		x = v[i];
		ft_dec(&x);
		printf("ft_dec(%d) -> %d\n", v[i], x);
		i++;
	}
	return (0);
}
