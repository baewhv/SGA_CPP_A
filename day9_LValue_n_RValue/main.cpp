#include<iostream>

using namespace std;

int main()
{
	const int a = 12;
	int b = 42;
	const int* cursor = &a;

	cursor = &b;

	int& nick = b;
	cout << nick << endl;

	nick = 52;
	cout << nick << " : " << b << endl;

	int* nick2 = &b;
	cout << *nick2 << endl;

	*nick2 = 54;
	cout << *nick2 << " : " << b << endl;


	int data3 = 123123;
	nick = data3;
	cout << nick << " : " << b << endl;
	b++;
	++b;
}