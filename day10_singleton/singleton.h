#pragma once
#include <iostream>
using namespace std;

class Singleton
{
private:
	Singleton() {};
	~Singleton() {};

	Singleton(const Singleton& other) {};
	Singleton& operator =(const Singleton& other) {};

	static Singleton* instance;
public:
	static Singleton* GetInstance();

	static void Delete()
	{
		delete instance;
	}

	void GetFPS();
};
