#include"StaticFunction.h"//staticFunction에 이미 iosteam을 
//using namespace std;

int main()
{
	for (int i = 0; i < 4; i++)
	{
		cout << ++global << endl;
	}

	cout << "end For " << global << " : " << &global << endl;
	//

	PrintGlobal();
	//함수 호출 시 global이 0으로?

	for (int i = 0; i < 4; i++)
	{
		cout << ++ext_global << endl;
	}

	cout << "end For " << ext_global << " : " << &ext_global << endl;
	//

	PrintExtGlobal();


	cout << endl;
	cout << "SF를 선언 조차 안했을 때." << StaticFunction::get_count() << endl;
	StaticFunction* instance[4] = {};

	for (int i = 0; i < 4 ;i++)
	{
		static int count = 0; //static이 유지됨.
		instance[i] = new StaticFunction(i * 100);
		instance[i]->Print();
		cout << "현재 n번째 객체를 생성하였습니다. " << ++count << endl;
	}

	cout << "SF 인스턴스 수" << StaticFunction::get_count() << endl;

	delete instance[2];
	cout << "SF 인스턴스 2번 제거" << StaticFunction::get_count() << endl;
	instance[2] = new StaticFunction(42);
	instance[2]->Print();
	cout << "SF 인스턴스 2번 새로 생성" << StaticFunction::get_count() << endl;

	for (int i = 0; i < 4; i++)
	{
		delete instance[i];
	}
	cout << "SF 인스턴스 수" << StaticFunction::get_count() << endl;
}