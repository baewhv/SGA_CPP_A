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

	}
}