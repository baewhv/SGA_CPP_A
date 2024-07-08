#include<iostream>
#include<string>

using namespace std;

int main()
{

	string str;
	cout << str << endl;
	cout << "문자열의 수용량? : " << str.capacity() << endl;

	str = "문자열을 직접 코드상에서 정의해 넣어보기";
	cout << str << endl;
	cout << "문자열 str 안에 있는 문자의 개수 : " << str.size() << endl;
	cout << "문자열 str 안에 있는 문자의 길이 : " << str.length() << endl;

	cout << "문자열의 최대 크기? : " << str.max_size() << endl;
	cout << "문자열의 수용량? : " << str.capacity() << endl;

	str += "\n 추가로 연산자 오버로딩은 여러가지가 있다.";
	cout << str << endl;
	cout << "추가된 문자열의 최대 크기? : " << str.max_size() << endl;
	cout << "추가된 문자열의 수용량? : " << str.capacity() << endl;
	


	

}