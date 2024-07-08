#include<iostream>
#include<string>

using namespace std;

int main()
{
	char sentence[101] = {};

	cout << "문장 입력" << endl;
	cin >> sentence;

	cout << "입력받은 문장 : " << sentence << endl;


	int count = 0;
	for (char c : sentence)
	{
		count++;
		if (c == '\0')
			break;
	}
	cout << count << endl;

	char* dyna_str;
	dyna_str = new char[count];
	strcpy_s(dyna_str, count, sentence);

	cout << "새로이 입력받은 형태 출력 : " << dyna_str << endl;


	count = 1;
	while (count != 0)
	{
		int* temp_int = new int(42);
		cout << temp_int << "를 일부러 무한히 출력하는 함수를 작성 중" << endl;
		double* dummy_data = new double[12800] {};
		//한 번 실행될 때마다1kb가 만들어짐.

		count++;
		if (count > 2000)
		{
			count = 0;
		}
		delete temp_int;
		delete[] dummy_data;
	}

	cout << "end" << endl;
	delete[] dyna_str;
}