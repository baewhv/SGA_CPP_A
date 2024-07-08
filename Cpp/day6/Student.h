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
	Student(int data1, int data2=4, int data3 = 1200);
	void Print();

	int GetClassNum()
	{
		return class_num;
	}
	void SetClassNum(int data)
	{
		class_num = data;
	}

};