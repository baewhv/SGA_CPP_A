#pragma once
#include<iostream>
using namespace std;



template<typename T1, typename T2> class Node
//클래스 선언 시 2개의 템플릿을 사용하는 자료형. 템플릿을 추가하면 더 많은 자료형을 사용할 수도 있다.
{
private:
	T1 first;
	T2 second;

	//둘이 같거나 다른 자료형이어도 문제는 없다.
	// 
public:
	Node(T1 var1, T2 var2);
	//템플릿을 적용한 클래스의 함수는 자동 생성 시 소스가 아닌 헤더에 생성됨.

	void SetFirst(T1 var) { frist = var };
	T GetFrist() { return first };
	void SetFirst(T2 var) { second = var };
	T GetFrist() { return second };

	void print()
	{
		cout << "First : " << first << ", Second : " << second << endl;
	}

	
};

template<typename T1, typename T2>
inline Node<T1, T2>::Node(T1 var1, T2 var2)
	: first(var1), second(var2)
{
};
