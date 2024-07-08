#include "Student.h"
#include<iostream>
#include <string>
using namespace std;

Student::Student()
{
	id = 1234;
	age = 17;
	class_num = 1;
	password = new int(id + age + class_num);
	cout << "기본 생성자 호출" << endl
		<< "id : " << id
		<< ", age : " << age
		<< ", class : " << class_num
		<< ", pw : " << *password << endl;
}

Student::Student(int data1, int data2, int data3)
{
	id = data1;
	age = data2;
	class_num = data3;
	password = new int(id + age + class_num);
	cout << "매개변수가 있는 생성자 호출" << endl
		<< "id : " << id
		<< ", age : " << age
		<< ", class : " << class_num
		<< ", pw : " << *password << endl;
}

void Student::Print()
{
	cout
		<< "id : " << id
		<< ", age : " << age
		<< ", class : " << class_num
		<< ", pw : " << *password << endl;
}



Student::~Student()
{
	delete password;//동적 할당 소멸
	cout << id << "를 가진 Student 클래스의 인스턴스의 소멸자가 호출되었습니다.." << endl;
}

//Student::Student(const Student& other)
//{
//	id = other.id;
//	age = other.age;
//	class_num = other.class_num;
//	password = new int(*other.password);
//	cout << "복사 생성자 호출" << endl;
//	Print();
//}

//void Student::operator+=(Student& other)
//{
//	id += other.id;
//	age += other.age;
//	class_num += other.class_num;
//	*password = *other.password;
//	cout << "연산자 오버로딩 += 호출" << endl;
//	Print();
//}
//
//Student& Student::operator=(Student& other)
//{
//	id = other.id;
//	age = other.age;
//	class_num = other.class_num;
//	*password = *other.password;
//	cout << "복사 대입 연산자 오버로딩 = 호출" << endl;
//	Print();
//	return *this;
//}

//Student::Student(Student&& other) noexcept
//{
//	age = other.age;
//	class_num = other.class_num;
//	id = other.id;
//	password = new int(*other.password);
//
//	other.id = 0;
//	other.age = 0;
//	other.class_num = 0;
//	other.password = nullptr;
//	cout << "이동 생성자 호출" << endl;
//	Print();
//}

//Student& Student::operator=(Student&& other) noexcept
//{
//	id = other.id;
//	age = other.age;
//	class_num = other.class_num;
//	*password = *other.password;
//
//	other.id = 0;
//	other.age = 0;
//	other.class_num = 0;
//	other.password = nullptr;
//	cout << "이동 대입 연산자 오버로딩 = 호출" << endl;
//	Print();
//	return *this;
//}