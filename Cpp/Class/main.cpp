#include <iostream>
using namespace std;

#include "Student.h"

int main()
{
	Student S, S2(1), S3(3, 4,5);
	
	
	Student S4(S2);


	cout << "S호출" << endl;
	S.Print();
	cout << "S2호출" << endl;
	S2.Print();
	cout << "S3호출" << endl;
	S3.Print();
	cout << "S4호출" << endl;
	S4.Print();

	//S3 = std::move(S);



}