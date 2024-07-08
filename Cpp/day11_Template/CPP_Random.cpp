#include"CPP_Random.h"
#include"Framework.h"

void CPP_Random()
{
	random_device rd;

	mt19937_64 gen(rd());

	uniform_int_distribution<char> random_int(0, 100);

	cout << endl << "[2] C++에서 난수 생성" << endl << endl;

	for (int i = 0; i < 25; i++)
	{
		cout << "0~100까지 범위 내에서 난수 생성 : " << random_int(gen) << endl;
	}
}
