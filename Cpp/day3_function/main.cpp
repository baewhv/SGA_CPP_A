#include <stdio.h>
#include "function.h"
int gloval = 10;
int main()
{
	printf("%d\n", pow(2, 10));

	int v1 = 42, v2 = 195;
	swap(v1, v2);

	swap(&v1, &v2);

	printf("%d : %d\n", v1, v2);


	int v3 = 42;
	int* vp;
	{
		v3 = 10;
		int v3 = 43;
		vp = &v3;

		printf("%d\n", v3);
	}
	printf("%d\n", v3);
}