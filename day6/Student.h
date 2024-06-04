#pragma once

class Student
{
private:
	int id;
	int age;
	int class_num;
protected:
public:
	Student();
	Student(int data1, int data2, int data3);
	void Print();
};