#include "function.h"

int pow(int value, int pow)
{
	int result = value;

	for (int i = 0; i < pow; i++)
	{
		result *= value;
	}
	return result;
}

void swap(int* v1, int* v2)
{
	int temp = *v1;
	*v1 = *v2;
	*v2 = temp;
}

void swap(int v1, int v2)
{
	int temp = v1;
	v1 = v2;
	v2 = temp;
}
