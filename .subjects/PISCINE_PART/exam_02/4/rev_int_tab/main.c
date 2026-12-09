#include <stdio.h>

void	rev_int_tab(int *tab, int size);

static void	test(int *tab, int size)
{
	int	i;

	rev_int_tab(tab, size);
	printf("size %d:", size);
	i = 0;
	while (i < size)
		printf(" %d", tab[i++]);
	printf("\n");
}

int	main(void)
{
	int	a[] = {42};
	int	b[] = {1, 2};
	int	c[] = {1, 2, 3, 4, 5};
	int	d[] = {-1, 0, 7, 7, 3, -2147483648};
	int	e[] = {9};

	test(e, 0);
	test(a, 1);
	test(b, 2);
	test(c, 5);
	test(d, 6);
	return (0);
}
