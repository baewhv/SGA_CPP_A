#include <stdio.h>

int main()
{
	printf("1. 포인터\n\n");


	int i1 = 4;
	int* int_pointer = &i1;

	printf("i1의 주소 : %p\ni1의 값 : %d\n\n", int_pointer, *int_pointer);


	int apple = 12, * fruit = &apple;

	printf("포인터 fruit의 값 : %d\n", *fruit);

	*fruit = 3;

	printf("포인터 fruit의 변경 값 : %d\n", *fruit);
	printf("apple의 값 : %d\n", apple);

	apple = 27;
	printf("포인터 fruit의 변경 값 : %d\n", *fruit);

	int pear = 16;
	fruit = &pear;
	printf("포인터가 가리키는 값 변경 : %d\n", *fruit);

	*fruit -= 10;
	printf("포인터가 가리키는 값 변경 : %d, 포인터가 가리키는 값 변경 : %p\n", *fruit, fruit);

	fruit -= 10;
	printf("포인터가 가리키는 값 변경 : %d, 포인터가 가리키는 값 변경 : %p\n", *fruit, fruit);




	fruit = &apple;
	printf("포인터가 가리키는 값 변경 : %d, 포인터가 가리키는 값 변경 : %p\n", *fruit, fruit);

	fruit = &pear;
	printf("포인터가 가리키는 값 변경 : %d, 포인터가 가리키는 값 변경 : %p\n", *fruit, fruit);

	pear += 30;
	apple -= 20;
	*fruit -= 10;

	printf("포인터가 가리키는 값 변경 : %d, 포인터가 가리키는 값 변경 : %p\n", *fruit, fruit);
	printf("애플 값: %d\n", apple);



	int relative[] = { 1,2,3,4,5 };
	int_pointer = relative;

	printf("int_pointer : %p\n *int_pointer : %d\nrelative : %p\nrelative[6] : %d\n", int_pointer, *(int_pointer+6), relative, relative[1]);

	int array1[4] = { 1,2,3,4 };
	int array2[6] = { 2,4,6,8,10,12 };

	int* array_point[2] = { array1, array2 };
	int** dbl_pointer = array_point;

	printf_s("이중 포인터 dbl_pointer의 주소 : %p, 의 값 : %p\n", dbl_pointer, *dbl_pointer);
	printf_s("이중 포인터의 각 포인터 주소 : %p, %p\n", *dbl_pointer, *(dbl_pointer+1));

	printf_s("각 배열의 주소 : %p, 의 값 : %p\n", array1, array2);

	printf_s("dbl_pointer가 가르키는 첫 값 : %d", **dbl_pointer);

	printf_s("dbl_pointer의 두번째 배열의 3번째 값 : %d", (*(dbl_pointer+1))[3]);

}