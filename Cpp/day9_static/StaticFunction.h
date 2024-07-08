#pragma once
#include "Global.h"
#include <iostream>

using namespace std;

static int global = 0;
extern int ext_global;

void PrintGlobal();
void PrintExtGlobal();

class StaticFunction
{
private:
	int id;
	int value;

	static int count;
	static int id_count;

public:

	StaticFunction(int value = 0);
	~StaticFunction();

	int get_id() { return id; }
	int get_value() { return value; }

	void Print()
	{
		cout << "ID : " << id << "| Value : " << value << endl;
	}

	static int get_count();
	//멤버 함수에 붙은 static.
	//전역 멤버 함수.
	//인스턴스가 만들어지지 않아도 사용 가능.

	/*
	1. 아직 인스턴스들이 초기화되지 않아도 사용할 수 있는 기능이 필요할 때.
		벡터의 연산.

	2. 클래스 전체적으로 관리하는 기능이 필요할 때.

	3. 1과는 반대로 인스턴스를 그냥 생성할 수 없어서 static 키워드를 이용해 인스턴스를 만들어야 하는 경우.
	-> singleton이라고 하는 개념에서 사용.

	이 전역 멤버 함수는 인스턴스를 통하지 않고도 호출할 수 있지만
	이 함수를 다른 클래스를 통해 호출했을 경우엔 초기화가 되지 않은 변수를 실행할 수없다?
	*/

};