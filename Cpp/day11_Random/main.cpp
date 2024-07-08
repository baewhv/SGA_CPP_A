#include"LinkedNode.h"

int main()
{
	int a = 12, b = 24;
	float c = 12.34f, d = 43.21f;
	double e = 152.127, f = 921.991;
	string g = "hello", h = "world";

	swap(a, b);
	swap(c, d);
	swap(e, f);
	swap(g, h);

	cout << "a : " << a << ", b : " << b << endl
		<< "c : " << c << ", d : " << d << endl
		<< "e : " << e << ", f : " << f << endl
		<< "g : " << g << ", h : " << h << endl;

	bool i = true, j = false;

	swap(i, j);
	cout << "i : " << i << ", j : " << j << endl;


}

template<typename T> void swap(T* a, T* b)
{

	T1 temp = *a;
	*a = *b;
	*b = temp;
}