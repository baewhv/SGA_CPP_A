#include "C_Random.h"
#include "Framework.h" //모든 파일에서 사용하게 될 헤더는 .cpp 쪽에서 추가.

void C_Random()
{
	cout << "- C스타일의 난수 구현법" << endl << endl;
	srand(1208347);
	int random = rand();

	cout << "첫 번째로 생성된, 고정된 시드값을 이용하는 난수 : " << random << endl;

	cout << "난수 5회 발생" << endl
		<< rand() << endl
		<< rand() << endl
		<< rand() << endl
		<< rand() << endl
		<< rand() << endl;
	
	cout << time(NULL) << "난수 5회 발생" << endl
		<< rand() << endl
		<< rand() << endl
		<< rand() << endl
		<< rand() << endl
		<< rand() << endl;

	cout << "10면체 주사위를 5회 굴림." << endl;
	for (int i = 0; i < 5; i++)
	{
		int dice = rand();
		cout << "나온 난수 : " << dice << ", 나온 주사위값 : " << dice % 10 + 1 << endl;
	}
}
