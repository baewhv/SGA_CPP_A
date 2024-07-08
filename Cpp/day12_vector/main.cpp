#include<iostream>

using namespace std;
#include<vector>
#include<algorithm>

int main()
{
	vector<int> int_vector = {};


	int_vector.push_back(1);
	cout << "int_vector의 크기 : " << int_vector.size() << endl
		<< "int_vector의 용량 : " << int_vector.capacity() << endl;
	int_vector.push_back(2);
	cout << "int_vector의 크기 : " << int_vector.size() << endl
		<< "int_vector의 용량 : " << int_vector.capacity() << endl;
	int_vector.push_back(3);
	cout << "int_vector의 크기 : " << int_vector.size() << endl
		<< "int_vector의 용량 : " << int_vector.capacity() << endl;
	int_vector.push_back(4);
	cout << "int_vector의 크기 : " << int_vector.size() << endl
		<< "int_vector의 용량 : " << int_vector.capacity() << endl;
	int_vector.push_back(5);
	cout << "int_vector의 크기 : " << int_vector.size() << endl
		<< "int_vector의 용량 : " << int_vector.capacity() << endl;
	//int a = 0;
	//for (int i = 0; i < 100; i++)
	//{
	//	int_vector.push_back(i);
	//	if (a < int_vector.capacity())
	//	{
	//		a = int_vector.capacity();
	//		cout << i << " : " << a << endl;
	//	}
	//}


	for (int i = 0; i < int_vector.size(); i++)
	{
		cout << int_vector.at(i) << " ";
	}
	cout << endl;

	for (int i = 0; i < (int)int_vector.size(); i++)
	{
		cout << int_vector[i] << " ";
	}
	cout << endl;

	int_vector.pop_back();
	for (int i = 0; i < int_vector.size(); i++)
	{
		cout << int_vector.at(i) << " ";
	}
	cout << endl;

	cout << "int_vector의 크기 : " << int_vector.size() << endl
		<< "int_vector의 용량 : " << int_vector.capacity() << endl;

	int_vector.insert(int_vector.begin() + 1, 10);
	int_vector.emplace_back(14);
	int_vector.insert(int_vector.end() - 1, 40);
	for (int i = 0; i < int_vector.size(); i++)
	{
		cout << int_vector.at(i) << " ";
	}
	cout << endl;
	
	cout << "int_vector의 크기 : " << int_vector.size() << endl
		<< "int_vector의 용량 : " << int_vector.capacity() << endl;


	int index = find(int_vector.begin(), int_vector.end(), 10) - int_vector.begin();

	cout << "int_vector 탐색 " << index << endl;

	sort(int_vector.begin(), int_vector.end());
	
	cout << "int_vector 정렬 ";
	for (int i = 0; i < int_vector.size(); i++)
	{
		cout << int_vector.at(i) << " ";
	}
	cout << endl;

	
} 