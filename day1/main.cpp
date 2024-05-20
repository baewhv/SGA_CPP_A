#include <stdio.h>

int main()
{
	int  i = 0;
	char c = 0;
	printf_s("%d, %d\n", i, c);

	i -= 1;
	c -= 1;
	printf_s("%d, %d\n", i, c);

	unsigned int  ii = 0;
	unsigned char cc = 0;

	printf_s("%d, %d\n", ii, cc);

	ii -= 1;		//¿Ö -1?
	cc -= 1;
	printf_s("%u, %d\n", ii, cc);
	/*
	0000
	0001

	0001
	0001

	0010
	*/
}