#include "Student.h"
#include<iostream>
using namespace std;

Student::Student()
{
	id = 1234;
	age = 17;
	class_num = 1;
	cout << "기본 생성자 호출"<< endl
		<< "id : " << id 
		<< ", age : " << age 
		<< ", class : " << class_num << endl;
}

Student::Student(int data1, int data2, int data3)
{
	id = data1;
	age = data2;
	class_num = data3;
	cout << "매개변수가 있는 생성자 호출" << endl
		<< "id : " << id
		<< ", age : " << age
		<< ", class : " << class_num << endl;
}

void Student::Print()
{
	cout << "id : " << id << ", age : " << age << ", class : " << class_num << endl;
}

