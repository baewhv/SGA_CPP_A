#include "merge.h"
#include "Framework.h"

map<int, int> Mergesort(map<int, int> data, int s_index, int e_index) //병합 정렬의 재귀형함수
{
	if (s_index == e_index)
	{
		return data;  //데이터를 더 나눌 수 없다면 반환.
	}
	//cout << "최소값" << s_index << " / "
	//	<< "중간값" << (e_index - s_index) / 2 + 1 + s_index << " / "
	//	<< "최대값" << e_index << endl;
	map<int, int> data1, data2;
	data1.insert(data.begin(), data.find((e_index - s_index) / 2 + 1 + s_index)); //데이터를 절반으로 나눔
	data2.insert(data.find((e_index - s_index) / 2 + 1 + s_index),data.end());
	data1 = Mergesort(data1, data1.begin()->first, data1.rbegin()->first); //절반으로 나눈 데이터를 나눌 수 있을 때 까지 나눔.
	data2 = Mergesort(data2, data2.begin()->first, data2.rbegin()->first);
	
	return mergeAssemble(data1, data2);//절반으로 나눈 데이터를 병합하여 반환.
}

static map<int, int> mergeAssemble(map<int, int>data1, map<int, int> data2)
{
	map<int, int> data;
	int index = data1.begin()->first;
	while (!data1.empty() || !data2.empty())
	{
		if (data1.empty())
		{
			for (auto a : data2)
			{
				data.insert({ index, a.second });
				index++;
			}
			break;
		}
		else if (data2.empty())
		{
			for (auto a : data1)
			{
				data.insert({ index, a.second });
				index++;
			}
			break;
		}
		if (data1.begin()->second < data2.begin()->second)
		{
			data.insert({ index, data1.begin()->second });
			data1.erase(data1.begin());
			index++;
		}
		else
		{
			data.insert({ index, data2.begin()->second });
			data2.erase(data2.begin());
			index++;
		}
	}
	//cout << data.begin()->first << " ~ " << data.rbegin()->first
	//	<< "병합" << endl;
	//for (auto i : data)
	//{
	//	cout << "[ " << i.first << " : " << i.second << " ] ";
	//}
	//cout << endl;
	return data;
}