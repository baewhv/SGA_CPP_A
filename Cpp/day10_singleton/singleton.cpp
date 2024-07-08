#include "singleton.h"

Singleton* Singleton::instance = nullptr;

Singleton* Singleton::GetInstance()
{
	if (instance == nullptr)
	{
		instance = new Singleton();
		std::cout << "Singleton 객체 " << instance << "가 생성되었습니다." << std::endl;

	}
	return instance;
}
#ifdef POINT
#endif
void Singleton::GetFPS()
{
	cout << "FPS 미구현" << endl;
}

