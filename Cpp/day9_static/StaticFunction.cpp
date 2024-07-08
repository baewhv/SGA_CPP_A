#include "StaticFunction.h"

int ext_global = 0;

int StaticFunction::count = 0;
int StaticFunction::id_count = 0;


void PrintGlobal()
{
	cout << "meanwhile, in Russia... " << global << " : " << &global << endl;

}

void PrintExtGlobal()
{
	cout << "meanwhile, in Japan... " << ext_global << " : " << &ext_global << endl;
}

StaticFunction::StaticFunction(int value)
	: value(value)
{
	count++;
	id_count++;

	id = id_count;
	//모든 변수를 할당
}
StaticFunction::~StaticFunction()
{
	count--;
	//동적할당하는 클래스는 아니지만 count를 전역 메소드로 관리하고 있어
	//소멸자에서 이를 제어하는 문구를 제작.
	//실제로는 복사생성자 또한 만들어야한다.
}

int StaticFunction::get_count()
{
	return count;
}


