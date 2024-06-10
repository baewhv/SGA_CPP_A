#include <iostream>
using namespace std;

#include "Student.h"

int main()
{
	Student s, s2(4321, 13, 2);
	s = std::move(s2);

	s.Print();
	s2.Print();

}