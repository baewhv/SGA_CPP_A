#include<iostream>

using namespace std;
//#include<set>
#include<map>
#include<utility>
#include<string>
#include<unordered_set>

int main()
{
	unordered_set<char> char_list = {};
	map<char, int> char_count = {};
	string input;

	cout << "사용된 알파벳의 개수를 판독할 영어 문장" << endl;
	getline(cin, input);
	cout << "getline : " << input << endl;
	/*cin >> input;
	cout << "test : " << input << endl;
	cin >> input;
	cout << "test : " << input << endl;
	cin >> input;
	cout << "test : " << input << endl;
	cin >> input;
	cout << "test : " << input << endl;*/

	for (char c : input)
	{
		if (c >= 'a' && c <= 'z')
			c -= 32;
		if (c >= 'A' && c <= 'Z')
		{
			char_list.insert(c);
			char_count[c]++;
		}
	}

	cout << "입력된 문장이 가지고 있는 알파벳 : " << endl;
	for (char c : char_list)
	{
		cout << c << ", ";
	}
	cout << endl;

	cout << "입력된 문장이 가지고 있는 알파벳들 : " << endl;
	for (auto data : char_count)
	//for (pair<char, int> data : char_count)
	{
		cout << data.first << " : " << data.second << endl;
	}

	
} 