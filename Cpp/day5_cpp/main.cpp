#include <iostream>


using namespace std;

void main()
{
	cout << "1. C++ 출력" << endl << endl;

	int go = 5;

	cout << "int go = " << go << endl;

	cout << "이런 식으로 "
		<< "문자열 2개 이상을 연속해 출력하는 것도 가능."
		<< endl;

	float real = 15.2562f;
	cout << "float : " << real << endl;

	printf("printf float 반올림 : %.2f\n", real);


	cout.precision(4);
	cout << "cout float 반올림 : " << real << endl;

	cout << "입력해주세요 : ";
	//cin >> go;
	cout << "입력받은 go 값 : " << go << endl;

	int rnd = rand();
	cout << rnd << " : " << rand();
}