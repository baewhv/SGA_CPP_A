#pragma once
#include <iostream>
#include <string>

class Student
{
private:
	int id;
	int age;
	int class_num;
	int* password;
protected:
public:
	Student();
	Student(int data1, int data2 = 4, int data3 = 1200);

	void Print();

	int GetClassNum()
	{
		return class_num;
	}
	void SetClassNum(int data)
	{
		class_num = data;
	}
	void SetPassword(int pw)
	{
		*password = pw;
	}


	~Student();

	//Student(const Student& other);
	//const : 매개 변수로 사용되는 이 값은 상수로서 취급한다.
	//이 함수 내부에서는 other라는 인스턴스의 메소드를 단 하나도 바꿀 수 없다.
	//읽기전용
	//매개변수로 호출되는 과정에서 생성자가 호출될 때 const 키워드는 그 생성자까지는 영향을 끼치지 않는다.
	
	//void operator+=(Student& other);

	//Student& operator=(Student& other);

	//Student(Student&& other) noexcept;

	//Student& operator=(Student&& other) noexcept;

};