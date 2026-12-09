#include <stdio.h>

int	ft_mul(int a, int b);

int	main(void)
{
	int	a[] = {2, -3, 0, 100, -7, 12345, 1};
	int	b[] = {3, 5, 9, -100, -6, 0, -1};
	int	i;

	i = 0;
	while (i < 7)
	{
		printf("ft_mul(%d, %d) = %d\n", a[i], b[i], ft_mul(a[i], b[i]));
		i++;
	}
	return (0);
}
