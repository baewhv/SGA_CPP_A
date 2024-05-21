#pragma once

int main()
{
	printf("%d\n", pow(2, 10));

	int v1 = 42, v2 = 195;
	swap(v1, v2);

	swap(&v1, &v2);

	printf("%d : %d\n", v1, v2);
}
