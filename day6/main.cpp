#include <iostream>
using namespace std;

#include "Student.h"

int main()
{
	Student s, s2(4321, 13, 2);
	s = s2;
	Student* ss = new Student();
	ss->Print();
	s.Print();
	//s.Print();
}